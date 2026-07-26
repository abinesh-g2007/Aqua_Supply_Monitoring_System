/*
 * ============================================================
 * Task 4: Water Flow Sensor Simulator (Non-blocking)
 * ============================================================
 * 
 * This simulates a water flow sensor at a ward supply point.
 * Features:
 * - Non-blocking timing using millis() (NO delay())
 * - Plausibility check (rejects impossible values)
 * - Smoothing (filters out single spikes)
 * - Outputs JSON format matching data.json
 * 
 * ============================================================
 */

// ===== CONSTANTS =====
#define SENSOR_PIN 2          // Flow sensor connected to pin 2
#define READ_INTERVAL 5000    // Read every 5 seconds (non-blocking)
#define SMOOTHING_WINDOW 5    // Number of readings for moving average

// ===== VARIABLES =====
// Timing
unsigned long lastReadTime = 0;

// Sensor simulation
int rawFlow = 0;
int smoothedFlow = 0;

// Smoothing (moving average)
int flowBuffer[SMOOTHING_WINDOW] = {0};
int bufferIndex = 0;
int bufferCount = 0;          // How many readings stored so far

// Plausibility limits
const int MIN_PLAUSIBLE_FLOW = 0;
const int MAX_PLAUSIBLE_FLOW = 10000;

// Device and Ward configuration
const char* deviceId = "DEV-001";
const char* ward = "Ward A";

// Reading counter
int readingId = 1;

// ============================================================
// 1. SETUP
// ============================================================
void setup() {
  Serial.begin(115200);
  
  pinMode(SENSOR_PIN, INPUT_PULLUP);
  
  Serial.println("=== Water Flow Sensor Simulator ===");
  Serial.println("Device: DEV-001");
  Serial.println("Ward: Ward A");
  Serial.println("Reading interval: 5 seconds");
  Serial.println("Smoothing window: 5 readings");
  Serial.println("Plausibility range: 0 - 10000 litres");
  Serial.println("=====================================");
  Serial.println();
  
  // Initialize buffer with zeros
  for (int i = 0; i < SMOOTHING_WINDOW; i++) {
    flowBuffer[i] = 0;
  }
}

// ============================================================
// 2. MAIN LOOP (NON-BLOCKING)
// ============================================================
void loop() {
  // NON-BLOCKING: Check if it's time to read
  unsigned long currentTime = millis();
  
  if (currentTime - lastReadTime >= READ_INTERVAL) {
    lastReadTime = currentTime;
    
    // 2a. Simulate raw sensor reading (with occasional faults)
    rawFlow = generateRawReading();
    
    // 2b. Plausibility Check - Reject impossible values
    if (isPlausible(rawFlow)) {
      
      // 2c. Add to smoothing buffer
      addToBuffer(rawFlow);
      
      // 2d. Calculate smoothed value
      smoothedFlow = calculateSmoothed();
      
      // 2e. Output the reading
      outputReading(smoothedFlow);
      
    } else {
      // Rejected - output warning
      Serial.print("[WARNING] Rejected implausible value: ");
      Serial.print(rawFlow);
      Serial.println(" litres");
    }
  }
  
  // Other non-blocking tasks can go here
  // (e.g., LED blink, button check, etc.)
}

// ============================================================
// 3. GENERATE RAW SENSOR READING (SIMULATION)
// ============================================================
int generateRawReading() {
  // Normal flow: 200 - 4500 litres (random)
  int normalFlow = random(200, 4500);
  
  // Occasionally inject faults to test plausibility
  int faultType = random(0, 20);  // 0-19
  
  if (faultType == 0) {
    // Fault 1: Negative value (impossible)
    return -5;
  } else if (faultType == 1) {
    // Fault 2: Huge outlier (impossible)
    return 99999;
  } else if (faultType == 2) {
    // Fault 3: Stuck reading (repeat last value)
    return (bufferCount > 0) ? flowBuffer[(bufferIndex - 1 + SMOOTHING_WINDOW) % SMOOTHING_WINDOW] : normalFlow;
  } else if (faultType == 3) {
    // Fault 4: Single spike (will be smoothed out)
    return random(8000, 12000);
  } else {
    // Normal reading with small variation
    return normalFlow + random(-50, 50);
  }
}

// ============================================================
// 4. PLAUSIBILITY CHECK
// ============================================================
bool isPlausible(int value) {
  // Check if value is within realistic range
  if (value < MIN_PLAUSIBLE_FLOW) {
    return false;  // Negative - impossible
  }
  if (value > MAX_PLAUSIBLE_FLOW) {
    return false;  // Too high - impossible
  }
  return true;     // Plausible
}

// ============================================================
// 5. SMOOTHING (MOVING AVERAGE)
// ============================================================
void addToBuffer(int value) {
  flowBuffer[bufferIndex] = value;
  bufferIndex = (bufferIndex + 1) % SMOOTHING_WINDOW;
  
  if (bufferCount < SMOOTHING_WINDOW) {
    bufferCount++;
  }
}

int calculateSmoothed() {
  if (bufferCount == 0) return 0;
  
  long sum = 0;
  for (int i = 0; i < bufferCount; i++) {
    sum += flowBuffer[i];
  }
  
  return sum / bufferCount;
}

// ============================================================
// 6. OUTPUT READING (JSON FORMAT)
// ============================================================
void outputReading(int flow) {
  // Get current timestamp
  char timestamp[30];
  getTimestamp(timestamp, sizeof(timestamp));
  
  // Determine valve state (simulate rotating schedule)
  const char* valveState = getValveState();
  
  // Output JSON
  Serial.print("{");
  Serial.print("\"reading_id\":");
  Serial.print(readingId++);
  Serial.print(",\"ward\":\"");
  Serial.print(ward);
  Serial.print("\",\"flow_litres\":");
  Serial.print(flow);
  Serial.print(",\"valve_state\":\"");
  Serial.print(valveState);
  Serial.print("\",\"recorded_at\":\"");
  Serial.print(timestamp);
  Serial.print("\",\"device_id\":\"");
  Serial.print(deviceId);
  Serial.println("\"}");
}

// ============================================================
// 7. GET TIMESTAMP
// ============================================================
void getTimestamp(char* buffer, int bufferSize) {
  // Simulate current time
  // In real hardware, you'd use an RTC or NTP
  // Here we simulate with a counter
  
  static int day = 24;
  static int hour = 8;
  static int minute = 0;
  
  // Increment time by 15 minutes each reading
  minute += 15;
  if (minute >= 60) {
    minute = 0;
    hour++;
    if (hour >= 24) {
      hour = 0;
      day++;
      if (day > 31) day = 1;
    }
  }
  
  snprintf(buffer, bufferSize, "2026-07-%02dT%02d:%02d:00Z", day, hour, minute);
}

// ============================================================
// 8. GET VALVE STATE (SIMULATE ROTATING SCHEDULE)
// ============================================================
const char* getValveState() {
  // Simple rotation: open for 2 readings, closed for 2 readings
  static int cycleCounter = 0;
  cycleCounter++;
  
  if (cycleCounter % 4 == 0 || cycleCounter % 4 == 1) {
    return "open";
  } else {
    return "closed";
  }
}