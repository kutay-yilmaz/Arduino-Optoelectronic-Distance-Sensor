/*
 * Project: Optoelectronic Distance Measurement & Signal Processing
 * Platform: Arduino Uno R3
 * Developer: Ismail Kutay Yilmaz
 * Description: Distance measurement using IR Photodiode with Moving Average Filter
 * and Inverse Square Law calibration.
 */

const int SENSOR_PIN = A0;   // Photodiode signal input
int baselineLight = 0;       // Ambient light calibration value

// === MATHEMATICAL MODEL CONSTANTS ===
const float SCALE_FACTOR = 140.0;  // Experimental scaling factor
const int   OFFSET_FIX   = 5;      // Zero-error correction constant
const float MIN_CM       = 0.0;    // Minimum measurement limit
const float MAX_CM       = 15.0;   // Maximum measurement limit

void setup() {
  Serial.begin(9600);
  Serial.println("System Initializing... Calibrating Ambient Light.");

  // --- AMBIENT LIGHT CALIBRATION ROUTINE ---
  long totalSum = 0;
  for (int i = 0; i < 20; i++) {
    totalSum += analogRead(SENSOR_PIN);
    delay(100);
  }
  baselineLight = totalSum / 20; // Average ambient light level
  
  Serial.print("Calibration Complete. Baseline Light Level: ");
  Serial.println(baselineLight);
}

void loop() {
  // --- DIGITAL FILTERING (MOVING AVERAGE) ---
  const int sampleSize = 40; 
  long sampleSum = 0;

  for (int i = 0; i < sampleSize; i++) {
    sampleSum += analogRead(SENSOR_PIN);
    delay(3); // Wait for ADC stability
  }

  int averageReading = sampleSum / sampleSize;
  
  // Remove ambient light from the signal
  int netSignal = averageReading - baselineLight;
  if (netSignal < 0) netSignal = 0;

  // --- MATHEMATICAL TRANSFORMATION & LINEARIZATION ---
  float distanceCm;

  // Signal Threshold Check
  if (netSignal > 3) {
    // Inverse Square Law Model: Distance = Factor / sqrt(Signal)
    distanceCm = (SCALE_FACTOR / sqrt(netSignal + OFFSET_FIX));
  } else {
    distanceCm = MAX_CM; // If no signal, assume max distance
  }

  // --- CONSTRAIN LIMITS ---
  distanceCm = constrain(distanceCm, MIN_CM, MAX_CM);

  // Data Visualization via Serial Monitor
  Serial.print("Signal Strength: ");
  Serial.print(netSignal);
  Serial.print(" | Measured Distance: ");
  Serial.print(distanceCm, 1);
  Serial.println(" cm");

  delay(50); // Loop stability
}