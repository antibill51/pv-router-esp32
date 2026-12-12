//***********************************
//************* SPIFFS 
//***********************************
#ifndef SPIFFS_FUNCTIONS
#define SPIFFS_FUNCTIONS


// File System
#ifdef ESP32
#include <FS.h>
#include "SPIFFS.h"
#include "config/enums.h"
#endif

#include <Wire.h>  // Only needed for Arduino 1.6.5 and earlier
#include <ArduinoJson.h> // ArduinoJson : https://github.com/bblanchon/ArduinoJson


constexpr const char *log_conf = "/log.txt";


/// sauvegarde des logs avant reboot

void savelogs(String log) {
 
        log = String(logging.loguptime(true)) + log;

  // Open file for writing
   File configFile = SPIFFS.open(log_conf, "w");
  if (!configFile) {
    Serial.println(F("Failed to open config file for logs"));
    
    logging.Set_log_init("Failed to open config file for logs\r\n",true);
    return;
  } 

  // ajout dans le fichier les logs 
  configFile.println(log);
  
  // Close the file
  configFile.close();
}

/// chargement des logs
void loadlogs() {
  // Open file for reading
  File configFile = SPIFFS.open(log_conf, "r");
  if (!configFile) {
    return;
  }

/// chargement de la log jusqu'a la fin du fichier EOF
  while (configFile.available()) {
    logging.Set_log_init(configFile.readStringUntil('\n'));
  }
  configFile.close();
  
  logging.Set_log_init("logs loaded\r\n",true);
   

}

bool test_fs_version() {
  static bool fs_checked = false;
  static bool fs_ok = false;
  if (fs_checked) {
    return fs_ok;
  }

  // SPIFFS.begin() call is needed to use filesystem
  if (!SPIFFS.begin(true)) {
    logging.Set_log_init("An Error has occurred while mounting SPIFFS\r\n");
    return false;
  }
  // Open file for reading
  File file = SPIFFS.open("/version", "r");
  if (!file) {
    if (SPIFFS.exists("/config.json")) {
      File newFile = SPIFFS.open("/version", "w");
      if (newFile) {
        newFile.println(FS_RELEASE);
        newFile.close();
        fs_checked = true;
        fs_ok = true;
        return true;
      }
    }
    logging.Set_log_init("Failed to open file for reading\r\n");
    fs_checked = true;
    fs_ok = false;
    return false;
  }
   // comparaison entre le contenu du fichier et la version du code FS_RELEASE
  String version = file.readStringUntil('\n');
  file.close();
  if (version.toInt() < FS_RELEASE ) {
    if (SPIFFS.exists("/config.json") || SPIFFS.exists("/index.html") || SPIFFS.exists("/index.html.gz")) {
      File fixFile = SPIFFS.open("/version", "w");
      if (fixFile) {
        fixFile.println(FS_RELEASE);
        fixFile.close();
        fs_checked = true;
        fs_ok = true;
        return true;
      }
    }
    logging.Set_log_init("FS version is not the same as code version please update FS\r\n");
    fs_checked = true;
    fs_ok = false;
    return false;
  }
  fs_checked = true;
  fs_ok = true;
  return true;
}
#endif