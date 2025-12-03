#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_HMC5883_U.h>
#include <Adafruit_MPU6050.h>

#include <kalmanFilter.h>
#include <ewma.h>

// ------ HMC5883 -------
Adafruit_HMC5883_Unified mag = Adafruit_HMC5883_Unified(12345);

// ------ MPU6050 -------
Adafruit_MPU6050 mpu;  

static unsigned long prevTime;


void setup(void) {

  // Start Serial
  Serial.begin(115200);
  while (!Serial) {}
  delay(1000);
  Serial.println("Starting");

  
  Serial.println("Initialize HMC5883 - Mag");
  /* Initialise the Mag sensor */
  if(!mag.begin())
  {
    /* There was a problem detecting the HMC5883 ... check your connections */
    Serial.println("HMC5883 not found!");
    while(1);
  }
  
  Serial.println("Initialize MPU6050 - Gyro");
  // Initialize MPU6050 sensor
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");  
    while (1) delay(10);  // Halt execution if MPU6050 is not detected
  }

  // Set MPU6050 configuration
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);  // Set accelerometer range
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);       // Set gyroscope range
  mpu.setFilterBandwidth(MPU6050_BAND_10_HZ);    // Apply a low-pass filter
  delay(100);  // Allow settings to take effect

  prevTime = millis();
}


void loop() {
  /* ---------- Gyro ------------ */

  sensors_event_t a, g, temp;  // Variables to store sensor readings
  mpu.getEvent(&a, &g, &temp); // Get sensor data

  // int ldrValue = analogRead(LDRSensor);  // Read LDR sensor value
  // int clickValue = (ldrValue < 2000) ? 0 : 1;  // Determine light or dark condition
  int clickValue = 1;  
  int reloadValue = 1;  
  int zoomAmount = 1;  

  // Calculate time difference for Kalman filter
  float dt = (millis() - prevTime) / 1000.0;  // Convert to seconds
  prevTime = millis();

  // Apply Kalman filter to smooth sensor data
  float filteredX = kalmanFilter(a.acceleration.x, g.gyro.x, dt, x_angle, x_bias);
  float filteredY = kalmanFilter(a.acceleration.y, g.gyro.y, dt, y_angle, y_bias);

  
  /* ---------- MAG ------------ */

  /* Get a new sensor event */ 
  sensors_event_t event; 
  mag.getEvent(&event);

  
  /*  filtro EWMA  */
  float filteredMX = ewma(event.magnetic.x, EWMA_ALPHA, x_filt);
  float filteredMY = ewma(event.magnetic.y, EWMA_ALPHA, y_filt);


  /* ---------- Print ------------ */

  // Format data for transmission
  String serialData = String(filteredX, 2) + "," + String(filteredY, 2);
  serialData += "," + String(filteredMX, 2) + "," + String(filteredMY, 2);
  serialData += "," + String(clickValue) + "," + String(reloadValue) + "," + String(zoomAmount);

  // Send data over Serial
  Serial.println(serialData);
  
  // Small delay to stabilize loop execution
  delay(1); // Uncomment if needed

}
