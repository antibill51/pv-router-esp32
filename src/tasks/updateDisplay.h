#ifndef TASK_UPDATE_DISPLAY
#define TASK_UPDATE_DISPLAY

#include <Arduino.h>

#include "../config/config.h"
#include "functions/appweb.h"
#include "functions/drawFunctions.h"
#include "functions/enphaseFunction.h"
#include "functions/froniusFunction.h"
#include "functions/display.h"

#ifdef DEVKIT1
#include "SSD1306Wire.h"
extern SSD1306Wire display;
#endif

#ifdef TTGO
#include <TFT_eSPI.h>
extern TFT_eSPI display;
#endif

extern DisplayValues gDisplayValues;
extern Configmodule configmodule;

#define TFT_PIN 4

/**
 * Metafunction that takes care of drawing all the different
 * parts of the display (or not if it's turned off).
 */
extern Memory task_mem; 

void updateDisplay(void* parameter) {
  for (;;) {
     if (ota_in_progress) {
       vTaskDelay(pdMS_TO_TICKS(1000));
       continue;
     }
     if ( gDisplayValues.option == 0 && digitalRead(TFT_PIN)==HIGH){
       if (displayMutex == NULL || xSemaphoreTake(displayMutex, pdMS_TO_TICKS(200)) == pdTRUE) {
         call_display();
         if (displayMutex != NULL) xSemaphoreGive(displayMutex);
       }
     }
      task_mem.task_updateDisplay = uxTaskGetStackHighWaterMark(nullptr);
      // Sleep for 4 seconds (with ±30ms jitter), then update display again!
      vTaskDelay(pdMS_TO_TICKS(4000 + (esp_random() % 61) - 30));
  } // for
} // updateDisplay




#endif
