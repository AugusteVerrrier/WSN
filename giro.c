// Functions and initializations to use the accelerometer and giroscope of the Cookies:

// Inclues needed for the use of the IMU sensors:

#include "imu.h" // For IMU
#include "icm20648.h" // For IMU

// --------------------------------------------------------------

  // Variables to be declared in the process:
  
  static float accelflo[3] = {0,0,0};
  static float gyroflo[3] = {0,0,0};
  static  int32_t accelint[3] = {0,0,0};
  static  int32_t gyroint[3] = {0,0,0};
  // ------------------------------------------------------------

  // Functions to be called after the begining of the process:
  
  GPIO_PinModeSet(gpioPortF, 11, gpioModePushPull, 1);		// inertial, set as out pin (PushPull)
  GPIO_PinOutSet(gpioPortF, 11);							// inertial, enabled

  IMU_init();
  IMU_config(20);
  
  // ------------------------------------------------------------
  
  // Functions to be called in the process event loop:

    IMU_getAccelerometerData(accelflo);			// results in mg (g ·10^-3)
    IMU_getGyroData(gyroflo);					// results in deg/s

    // since Contiki does not print floats, we need to make the measurements int variables
	for (int i = 0; i < 3; i++){
		accelint[i] = (int32_t) 1000*accelflo[i];
		gyroint[i] = (int32_t) gyroflo[i];
	}

    printf("Acceleration: %ld, %ld, %ld (g x10-3)\n", accelint[0], accelint[1], accelint[2]);
    printf("Angular acceleration: %ld, %ld, %ld (deg/s)\n\n", gyroint[0], gyroint[2], gyroint[2]);
	
  // ------------------------------------------------------------