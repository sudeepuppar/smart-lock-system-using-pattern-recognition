/*****************************************************************************
 * SMART LOCK - INTEGRATED v4 (SERVO + LEDs + 25-REFERENCE RECOGNISER)
 * TLE493D-P3B6 (on XMC1100 MS2GO) + SG90 SERVO + GREEN LED + RED LED
 *
 * Pattern matched  -> green LED on + servo rotates to 90 degrees
 * Pattern wrong    -> red LED blinks 3 times, servo does not move
 *
 * B = Begin pattern entry
 * S = Submit pattern
 * R = Reset and return servo to 0 degrees
 * U = TEST: move servo to 90 degrees
 * L = TEST: move servo to 0 degrees
 *
 * Correct pattern: 1 -> 5 -> 9 -> 8 -> 7 -> 3
 *
 * WHAT CHANGED FROM v3
 *  Only the pattern-recognition part is new: the calibration table, the
 *  position detection and the position acceptance. The sensor read, servo,
 *  LED, setup, serial commands and the 10-second entry limit are your
 *  v3 code, unchanged.
 *
 * HOW RECOGNITION WORKS
 *  1. Smooth the last few readings.
 *  2. Find the nearest of 25 MEASURED references (9 cells + 12 edge
 *     midpoints + 4 block centres).
 *  3. Accept it only if the reading is close to that reference
 *     (inside 0.45 x the distance to the nearest other reference).
 *  4. Only cells count. Midpoints and block centres are "in transit".
 *  5. NO PAUSE NEEDED: a cell is confirmed after 2 consecutive readings
 *     (about 10 ms) at that cell while the magnet keeps moving.
 *  6. The new cell must be a neighbour (8 directions) of the last one.
 *  7. A cell already stored is never counted again (no revisits).
 *  8. A straight 2-cell jump (e.g. 7 -> 3) is legal if the middle cell (5)
 *     was already visited.
 *  The magnet must pass over EVERY cell of the password, including the
 *  middle cell of a diagonal (so the 1->9 diagonal is entered as 1-5-9).
 *
 * POWER NOTE: power the servo from a separate 5V supply (join GND with the
 * board) and add a 470-1000 uF capacitor across servo 5V and GND.
 *****************************************************************************/

#include <Wire.h>
#include <math.h>

// ---------------- SETTINGS ----------------

#define USE_GREEN 1             // 1 = green LED enabled
#define USE_RED 1               // 1 = red LED enabled
#define RELEASE_PIN_AFTER_MOVE 1 // 1 = servo pin goes back to INPUT after a move
#define SHOW_DIAGNOSTICS 1      // 1 = print live readings every 50 ms while entering

// ---------------- SENSOR CONFIGURATION ----------------

#define ADDRESS 0x5D
#define LSB2mT 118.0
#define VDD_pin 8

uint8_t buf[8];

// ---------------- OUTPUT PINS ----------------

#define SERVO_PIN 3
#define GREEN_LED 5
#define RED_LED 4

#define SERVO_LOCK_US 1000      // 0 degrees
#define SERVO_UNLOCK_US 2000    // 90 degrees
#define SERVO_MOVE_MS 1500      // how long pulses are sent per move

// ---------------- PATTERN CONFIGURATION ----------------

const int PATTERN_LENGTH = 6;
const int MAX_INPUT_POSITIONS = 9;

const int savedPattern[PATTERN_LENGTH] = {
  1, 5, 9, 8, 7, 3
};

int enteredPattern[MAX_INPUT_POSITIONS];
int enteredCount = 0;
bool visited[9];            // cells already stored in this entry (never counted twice)

// ---------------- CALIBRATION VALUES ----------------
// 25 measured references, same units as readSensor() output (raw / LSB2mT).
// Index 0..8  = cells 1..9 (these can become password digits)
// Index 9..24 = transit points: edge midpoints and block centres
//               (never stored as password digits)
const int NUM_CELLS = 9;
const int NUM_REFS  = 25;

const float REF[NUM_REFS][3] = {
  {  -0.4468,   -0.6701,   -0.3981 },  // 0  P1
  {  -2.5182,   -0.0696,   -0.4440 },  // 1  P2
  {  -0.9835,    0.8221,   -0.4768 },  // 2  P3
  {  -1.0234,   -3.9179,   -0.0915 },  // 3  P4
  { -12.9049,   -2.6520,   25.2880 },  // 4  P5
  {  -1.0063,    5.4881,    0.1211 },  // 5  P6
  {   0.9818,   -1.4313,   -0.4635 },  // 6  P7
  {   4.4553,   -0.5013,   -0.1768 },  // 7  P8
  {   1.1045,    1.4900,   -0.5969 },  // 8  P9
  {  -1.5176,   -0.8625,   -0.4393 },  // 9  M12
  {  -2.1489,    0.8039,   -0.4661 },  // 10 M23
  {  -4.6099,  -11.6714,    7.9032 },  // 11 M45
  {  -5.2495,   12.9516,    9.4807 },  // 12 M56
  {   2.7170,   -2.0292,   -0.3418 },  // 13 M78
  {   3.1971,    1.8426,   -0.4453 },  // 14 M89
  {  -1.4728,   -2.0640,   -0.4000 },  // 15 M14
  {  -9.7983,   -0.4802,    3.2925 },  // 16 M25
  {  -1.7352,    2.4375,   -0.4526 },  // 17 M36
  {   0.8962,   -3.4690,   -0.1861 },  // 18 M47
  {  12.1552,   -3.2497,   15.1543 },  // 19 M58
  {   1.2213,    4.0057,   -0.1984 },  // 20 M69
  {  -5.3365,   -3.6269,    0.7913 },  // 21 C1245
  {  -6.1561,    4.1993,    1.2598 },  // 22 C2356
  {   4.7193,   -9.3183,    5.3997 },  // 23 C4578
  {   6.4709,    9.6304,    6.7508 },  // 24 C5689
};

const char* const REF_NAME[NUM_REFS] = {
  "P1", "P2", "P3", "P4", "P5", "P6", "P7", "P8", "P9",
  "M12", "M23", "M45", "M56", "M78", "M89", "M14", "M25", "M36",
  "M47", "M58", "M69", "C1245", "C2356", "C4578", "C5689"
};

// Idle field with no magnet (measured, 39 readings)
const float IDLE_X = -0.0243;
const float IDLE_Y =  0.0193;
const float IDLE_Z = -0.0106;

float refRadiusSq[NUM_REFS];    // filled in setup(): cells use CELL_FRACTION vs other cells, transit points use ACCEPT_FRACTION vs all

// ---------------- DETECTION SETTINGS ----------------

const unsigned long SAMPLE_INTERVAL_MS = 5;
const unsigned long MAX_ENTRY_TIME_MS = 10000;

const int           SMOOTH_N          = 2;      // moving-average length (samples), small = fast response
const unsigned long DWELL_MS          = 0;      // 0 = no hold time needed (raise only if false cells appear)
const int           MIN_DWELL_SAMPLES = 2;      // consecutive readings at a cell to confirm it
const unsigned long GRACE_MS          = 20;     // tolerated flicker off the cell
const float         ACCEPT_FRACTION   = 0.50;   // transit points: accept radius = this x distance to nearest other reference
const float         CELL_FRACTION     = 0.70;   // cells: accept radius = this x distance to nearest other CELL (generous, so a hand path that misses the exact spot still counts)
const float         TRANSIT_RATIO     = 1.5;    // a cell is rejected if a transit point is closer than (cell distance / this)
const float         NO_MAGNET_MT      = 0.40;   // closer than this to idle = no magnet

// ---------------- PROGRAM STATE ----------------

bool patternActive = false;
bool sensorReady = false;

unsigned long patternStartTime = 0;
unsigned long lastSampleTime = 0;

// smoothing buffer
float smoothBuf[SMOOTH_N][3];
int   smoothCount = 0;
int   smoothHead = 0;

// dwell tracking
int           candidateCell = -1;       // cell index 0..8 being held, -1 = none
unsigned long candidateStart = 0;
unsigned long candidateLastSeen = 0;
int           candidateSamples = 0;
bool          candidateDone = false;    // already confirmed during this hold

// ======================================================
// LED CONTROL (each LED is switched by USE_GREEN and USE_RED)
// ======================================================

// LED pins are NOT touched at startup. Each LED pin is set as an output
// only when it is needed, and released (INPUT) afterwards. This keeps the
// pins in the same state as the servo-only sketch whenever the servo moves.
void ledsInit()
{
  // intentionally empty
}

void greenOn(bool on)
{
#if USE_GREEN
  pinMode(GREEN_LED, OUTPUT);

  if (on)
  {
    digitalWrite(GREEN_LED, HIGH);   // stays on (pin stays an output)
  }
  else
  {
    digitalWrite(GREEN_LED, LOW);
    pinMode(GREEN_LED, INPUT);       // release the pin before the servo moves
  }
#endif
}

void blinkRed3()
{
#if USE_RED
  pinMode(RED_LED, OUTPUT);

  for (int i = 0; i < 3; i++)
  {
    digitalWrite(RED_LED, HIGH);
    delay(300);
    digitalWrite(RED_LED, LOW);
    delay(300);
  }

  pinMode(RED_LED, INPUT);           // release the pin after blinking
#endif
}

// ======================================================
// SERVO CONTROL
// ======================================================

// Sends 1000us (0 deg) or 2000us (90 deg) pulses every 20 ms
// for SERVO_MOVE_MS, then releases the pin.
void moveServo(unsigned int pulseUs)
{
  pinMode(SERVO_PIN, OUTPUT);

  unsigned long start = millis();
  unsigned long pulses = 0;

  while (millis() - start < SERVO_MOVE_MS)
  {
    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulseUs);
    digitalWrite(SERVO_PIN, LOW);
    delay(20);
    pulses++;
  }

  Serial.print("Servo pulses sent: ");
  Serial.println(pulses);

#if RELEASE_PIN_AFTER_MOVE
  pinMode(SERVO_PIN, INPUT);
#endif
}

void unlockSystem()
{
  Serial.println("CORRECT PATTERN!");
  Serial.println("Servo -> 90 degrees (2000us)");

  // Servo moves FIRST, then the green LED turns on, so the LED
  // current never adds to the servo's starting surge.
  moveServo(SERVO_UNLOCK_US);
  greenOn(true);

  Serial.println("ACCESS GRANTED");
}

void lockSystem()
{
  Serial.println("Servo -> 0 degrees (1000us)");

  greenOn(false);              // LED off and pin released, then move servo
  moveServo(SERVO_LOCK_US);

  Serial.println("LOCKED");
}

// ======================================================
// READ TLE493D SENSOR
// ======================================================

bool readSensor(float &x, float &y, float &z)
{
  uint8_t received =
      Wire.requestFrom((uint8_t)ADDRESS, (uint8_t)8);

  if (received != 8)
  {
    while (Wire.available())
    {
      Wire.read();
    }

    return false;
  }

  for (int i = 0; i < 8; i++)
  {
    buf[i] = Wire.read();
  }

  int16_t rawX =
      (int16_t)(((uint16_t)buf[0] << 8) |
      ((buf[1] & 0x3F) << 2)) >> 2;

  int16_t rawY =
      (int16_t)(((uint16_t)buf[2] << 8) |
      ((buf[3] & 0x3F) << 2)) >> 2;

  int16_t rawZ =
      (int16_t)(((uint16_t)buf[4] << 8) |
      ((buf[5] & 0x3F) << 2)) >> 2;

  x = (float)rawX / LSB2mT;
  y = (float)rawY / LSB2mT;
  z = (float)rawZ / LSB2mT;

  return true;
}

// ======================================================
// NEW RECOGNISER
// ======================================================

// Accept radius of each reference = ACCEPT_FRACTION x distance to its
// nearest other reference. Called once from setup().
void computeRadii()
{
  for (int i = 0; i < NUM_REFS; i++)
  {
    float nearestSq = 1e30;

    // cells are compared with the other CELLS only; transit points with everything
    int jEnd = (i < NUM_CELLS) ? NUM_CELLS : NUM_REFS;

    for (int j = 0; j < jEnd; j++)
    {
      if (i == j) continue;

      float dx = REF[i][0] - REF[j][0];
      float dy = REF[i][1] - REF[j][1];
      float dz = REF[i][2] - REF[j][2];
      float d2 = dx * dx + dy * dy + dz * dz;

      if (d2 < nearestSq) nearestSq = d2;
    }

    float f = (i < NUM_CELLS) ? CELL_FRACTION : ACCEPT_FRACTION;
    refRadiusSq[i] = nearestSq * f * f;
  }
}

// Two cells (0..8) are neighbours if they differ by at most one row and
// at most one column (all 8 directions).
bool isNeighbour(int a, int b)
{
  if (a == b) return false;

  int dr = abs(a / 3 - b / 3);
  int dc = abs(a % 3 - b % 3);

  return (dr <= 1 && dc <= 1);
}

// A move is legal if the new cell is a neighbour of the last one, OR it is
// a straight jump of two cells (row, column or diagonal) over a middle cell
// that has ALREADY been visited. Example: 7 -> 3 is legal when 5 was visited.
bool isLegalMove(int a, int b)
{
  if (isNeighbour(a, b)) return true;

  int dr = abs(a / 3 - b / 3);
  int dc = abs(a % 3 - b % 3);

  if ((dr == 0 || dr == 2) && (dc == 0 || dc == 2) && !(dr == 0 && dc == 0))
  {
    int mid = ((a / 3 + b / 3) / 2) * 3 + ((a % 3 + b % 3) / 2);
    return visited[mid];
  }

  return false;
}

// Returns a CELL index 0..8 if the reading is at a cell, a transit-point
// index 9..24 if it is clearly at a midpoint/centre (display only), or -1
// if it is between references or the magnet is absent.
int classify(float x, float y, float z, float &bestDistance)
{
  float ix = x - IDLE_X;
  float iy = y - IDLE_Y;
  float iz = z - IDLE_Z;

  if (ix * ix + iy * iy + iz * iz < NO_MAGNET_MT * NO_MAGNET_MT)
  {
    bestDistance = -1.0;
    return -1;                       // magnet lifted / absent
  }

  int bestCell = -1, bestTransit = -1;
  float cellSq = 1e30, transitSq = 1e30;

  for (int i = 0; i < NUM_REFS; i++)
  {
    float dx = x - REF[i][0];
    float dy = y - REF[i][1];
    float dz = z - REF[i][2];
    float d2 = dx * dx + dy * dy + dz * dz;

    if (i < NUM_CELLS) { if (d2 < cellSq)    { cellSq = d2;    bestCell = i; } }
    else               { if (d2 < transitSq) { transitSq = d2; bestTransit = i; } }
  }

  // A cell counts if the reading is inside its (generous) radius AND no
  // transit point is clearly closer. This lets a hand path that passes a
  // little beside the exact calibration spot still count.
  if (cellSq <= refRadiusSq[bestCell] &&
      cellSq <= TRANSIT_RATIO * TRANSIT_RATIO * transitSq)
  {
    bestDistance = sqrt(cellSq);
    return bestCell;
  }

  bestDistance = sqrt(transitSq < cellSq ? transitSq : cellSq);

  if (transitSq <= refRadiusSq[bestTransit]) return bestTransit;

  return -1;
}

// ======================================================
// PATTERN HANDLING
// ======================================================

void clearCandidate()
{
  candidateCell = -1;
  candidateSamples = 0;
  candidateDone = false;
}

void clearVisited()
{
  for (int i = 0; i < 9; i++) visited[i] = false;
}

void clearSmoothing()
{
  smoothCount = 0;
  smoothHead = 0;
}

void resetPattern()
{
  enteredCount = 0;
  clearVisited();

  clearCandidate();
  clearSmoothing();

  patternActive = false;

  Serial.println();
  Serial.println("Pattern reset.");
  Serial.println("Send B to begin a new pattern.");
}

void beginPattern()
{
  enteredCount = 0;
  clearVisited();

  clearCandidate();
  clearSmoothing();

  patternStartTime = millis();
  lastSampleTime = 0;

  patternActive = true;

  Serial.println();
  Serial.println("================================");
  Serial.println("PATTERN ENTRY STARTED");
  Serial.println("Move magnet through the grid.");
  Serial.println("Move the magnet over the cells of your pattern.");
  Serial.println("Maximum time: 10 seconds");
  Serial.println("Send S to submit, R to reset.");
  Serial.println("================================");
}

// A cell (0..8) has been held long enough: apply the neighbour gate and store it.
void confirmCell(int cell)
{
  int position = cell + 1;

  if (enteredCount >= MAX_INPUT_POSITIONS)
  {
    Serial.println("Pattern full - send S to submit or R to reset.");
    return;
  }

  // A cell that was already stored is never considered again, even if
  // the magnet passes over it later on its way to another cell.
  if (visited[cell])
  {
    return;
  }

  if (enteredCount > 0)
  {
    int last = enteredPattern[enteredCount - 1] - 1;   // 0..8

    // Not a legal move from the last confirmed cell
    if (!isLegalMove(last, cell))
    {
      Serial.print("Ignored: ");
      Serial.print(position);
      Serial.print(" cannot be reached from ");
      Serial.println(last + 1);
      return;
    }
  }

  enteredPattern[enteredCount] = position;
  enteredCount++;
  visited[cell] = true;

  Serial.print("Detected Position: ");
  Serial.println(position);

  Serial.print("Pattern so far: ");

  for (int i = 0; i < enteredCount; i++)
  {
    Serial.print(enteredPattern[i]);

    if (i < enteredCount - 1)
    {
      Serial.print(" -> ");
    }
  }

  Serial.println();
}

// One sensor sample goes through here.
void processSample(float x, float y, float z, unsigned long now)
{
  // 1. moving average
  smoothBuf[smoothHead][0] = x;
  smoothBuf[smoothHead][1] = y;
  smoothBuf[smoothHead][2] = z;

  smoothHead = (smoothHead + 1) % SMOOTH_N;
  if (smoothCount < SMOOTH_N) smoothCount++;

  float sx = 0, sy = 0, sz = 0;

  for (int i = 0; i < smoothCount; i++)
  {
    sx += smoothBuf[i][0];
    sy += smoothBuf[i][1];
    sz += smoothBuf[i][2];
  }

  sx /= smoothCount;
  sy /= smoothCount;
  sz /= smoothCount;

  // 2. classify against the 25 references
  float distance;
  int ref = classify(sx, sy, sz, distance);

#if SHOW_DIAGNOSTICS
  // Display diagnostic readings every 50 ms
  static unsigned long lastDebugTime = 0;

  if (now - lastDebugTime >= 50)
  {
    lastDebugTime = now;

    Serial.print("X: ");
    Serial.print(sx, 2);

    Serial.print(" Y: ");
    Serial.print(sy, 2);

    Serial.print(" Z: ");
    Serial.print(sz, 2);

    Serial.print(" | Nearest: ");
    if (ref >= 0) Serial.print(REF_NAME[ref]);
    else          Serial.print("none");

    Serial.print(" | Distance: ");
    Serial.println(distance, 2);
  }
#endif

  // 3. dwell logic: only cells (not transit points) count
  if (ref >= 0 && ref < NUM_CELLS)
  {
    if (ref == candidateCell)
    {
      candidateSamples++;
      candidateLastSeen = now;
    }
    else
    {
      candidateCell = ref;                 // new cell starts a new dwell
      candidateStart = now;
      candidateLastSeen = now;
      candidateSamples = 1;
      candidateDone = false;
    }

    if (!candidateDone &&
        candidateSamples >= MIN_DWELL_SAMPLES &&
        (now - candidateStart) >= DWELL_MS)
    {
      candidateDone = true;
      confirmCell(ref);
    }
  }
  else
  {
    // transit point, in between, or no magnet: forgive a short flicker
    if (candidateCell >= 0 && (now - candidateLastSeen) > GRACE_MS)
    {
      clearCandidate();
    }
  }
}

void submitPattern()
{
  patternActive = false;

  clearCandidate();
  clearSmoothing();

  bool match = (enteredCount == PATTERN_LENGTH);

  if (match)
  {
    for (int i = 0; i < PATTERN_LENGTH; i++)
    {
      if (enteredPattern[i] != savedPattern[i])
      {
        match = false;
        break;
      }
    }
  }

  Serial.println();
  Serial.println("================================");
  Serial.println("PATTERN SUBMITTED");
  Serial.println("================================");

  Serial.print("Entered pattern: ");

  if (enteredCount == 0)
  {
    Serial.println("No positions detected.");
  }
  else
  {
    for (int i = 0; i < enteredCount; i++)
    {
      Serial.print(enteredPattern[i]);

      if (i < enteredCount - 1)
      {
        Serial.print(" -> ");
      }
    }

    Serial.println();
  }

  Serial.print("Saved pattern:   ");

  for (int i = 0; i < PATTERN_LENGTH; i++)
  {
    Serial.print(savedPattern[i]);

    if (i < PATTERN_LENGTH - 1)
    {
      Serial.print(" -> ");
    }
  }

  Serial.println();

  if (match)
  {
    Serial.println("Pattern matched successfully!");
    unlockSystem();          // servo rotates to 90 degrees
  }
  else
  {
    Serial.println("ACCESS DENIED - INCORRECT PATTERN");
    blinkRed3();             // does nothing if USE_RED is 0
  }

  Serial.println();
  Serial.println("Send B to try again, or R to lock.");
  Serial.println("================================");
}

// ======================================================
// SERIAL COMMANDS
// ======================================================

void handleSerialCommand()
{
  while (Serial.available())
  {
    char command = Serial.read();

    if (command == 'b' || command == 'B')
    {
      if (!patternActive)
      {
        beginPattern();
      }
      else
      {
        Serial.println("Pattern entry already active.");
      }
    }

    else if (command == 's' || command == 'S')
    {
      if (patternActive)
      {
        submitPattern();
      }
      else
      {
        Serial.println("No active pattern. Send B first.");
      }
    }

    else if (command == 'r' || command == 'R')
    {
      lockSystem();
      resetPattern();
    }

    else if (command == 'u' || command == 'U')
    {
      Serial.println("TEST: servo to 90 degrees");
      unlockSystem();
    }

    else if (command == 'l' || command == 'L')
    {
      Serial.println("TEST: servo to 0 degrees");
      lockSystem();
    }
  }
}

// ======================================================
// SETUP
// ======================================================

void setup()
{
  Serial.begin(115200);

  ledsInit();

  // Sensor power initialization
  pinMode(VDD_pin, OUTPUT);

  digitalWrite(VDD_pin, HIGH);
  delay(100);

  digitalWrite(VDD_pin, LOW);

  // Initialize I2C
  Wire.begin();
  Wire.setClock(400000);

  delay(100);

  // Configure TLE493D
  Wire.beginTransmission(ADDRESS);
  Wire.write(0x0A);
  Wire.write(0xC6);
  Wire.write(0x02);

  uint8_t sensorResult = Wire.endTransmission();

  delay(100);

  sensorReady = (sensorResult == 0);

  computeRadii();            // new: accept radius for each reference

  Serial.println();
  Serial.println("================================");
  Serial.println("   SMART LOCK - INTEGRATED v4 (SERVO + LEDs)");
  Serial.println("================================");
  Serial.println("*** BOOT / RESET OCCURRED ***");

  Serial.println("Commands: B begin, S submit, R reset/lock,");
  Serial.println("          U test unlock, L test lock");

  if (sensorReady)
  {
    Serial.println("Sensor initialized successfully.");
  }
  else
  {
    Serial.println("SENSOR INITIALIZATION ERROR! Check I2C.");
  }

  Serial.println("Ready. Send B to begin.");
  Serial.println("================================");
}

// ======================================================
// MAIN LOOP
// ======================================================

void loop()
{
  handleSerialCommand();

  // Do not read sensor until B is received
  if (!sensorReady || !patternActive)
  {
    return;
  }

  // Stop pattern entry after 10 seconds
  if (millis() - patternStartTime >= MAX_ENTRY_TIME_MS)
  {
    Serial.println();
    Serial.println("10-second entry time reached.");

    submitPattern();
    return;
  }

  // Sensor sampling interval
  if (millis() - lastSampleTime >= SAMPLE_INTERVAL_MS)
  {
    lastSampleTime = millis();

    float x, y, z;

    if (readSensor(x, y, z))
    {
      processSample(x, y, z, millis());
    }
    else
    {
      Serial.println("I2C READ ERROR");
    }
  }
}
