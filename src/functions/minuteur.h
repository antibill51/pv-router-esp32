#ifndef MINUTEUR_FUNCTIONS
#define MINUTEUR_FUNCTIONS

/// fonction pour la programmation du minuteur
#include <Wire.h> 
#include <ArduinoJson.h> // ArduinoJson : https://github.com/bblanchon/ArduinoJson

#include <NTPClient.h>
#include <WiFiUdp.h>
#include <TimeLib.h>

// File System
#ifdef ESP32
  #include <FS.h>
  #include "SPIFFS.h"
  #include "config/enums.h"
#endif

#include "config/config.h"


extern DisplayValues gDisplayValues;
extern Config config; 

struct tm timeinfo;
epoc actual_time;

/// @brief ///////init du NTP 
void ntpinit() {
      // Configurer le serveur NTP et le fuseau horaire
  configTzTime("CET-1CEST-2,M3.5.0/02:00:00,M10.5.0/03:00:00", NTP_SERVER);  //Voir Time-Zone: https://sites.google.com/a/usapiens.com/opnode/time-zones
  getLocalTime( &timeinfo );
  Serial.println(asctime(&timeinfo));
  
}

//////// structure pour les programmateurs. 
struct Programme {
  public:
    char heure_demarrage[6]; // NOSONAR
    char heure_arret[6]; // NOSONAR
    int temperature=50;
    bool run; 
    int heure;
    int minute;

  private:char name_minuteur[12];  // NOSONAR
  
  // setter name 
  public:void Set_name(String setter) {strlcpy(name_minuteur, setter.c_str(), sizeof(name_minuteur)); }


  /// @brief sauvegarde
  /// @param programme_conf 
  public:void saveProgramme() {

        JsonDocument doc;

              ////vérification cohérence des données
        if (check_data(heure_demarrage)) {strcpy(heure_demarrage, "00:00"); }
        if (check_data(heure_arret)) {strcpy(heure_arret, "00:00"); }
      
        // Set the values in the document
        doc["heure_demarrage"] = heure_demarrage;
        doc["heure_arret"] = heure_arret;
        doc["temperature"] = temperature;
        
          // Open file for writing
        File configFile = SPIFFS.open(name_minuteur, "w");
        if (!configFile) {
          Serial.println(F("Failed to open config file for writing"));
          return;
        }

        // Serialize JSON to file
        if (serializeJson(doc, configFile) == 0) {
          Serial.println(F("Failed to write to file"));
        }
        
        configFile.close();
  }

  /// @brief chargement
  /// @param programme_conf 
  

  public:bool loadProgramme() {
        File configFile = SPIFFS.open(name_minuteur, "r");

        JsonDocument doc;

        // Deserialize the JSON document
        DeserializationError error = deserializeJson(doc, configFile);
        if (error) {
          Serial.println(F("Failed to read minuterie config "));
          return false;
        }
      
        strlcpy(heure_demarrage,                  // <- destination
                doc["heure_demarrage"] | "", // <- source
                sizeof(heure_demarrage));         // <- destination's capacity
        
        strlcpy(heure_arret,                  // <- destination
                doc["heure_arret"] | "", // <- source
                sizeof(heure_arret));         // <- destination's capacity
        temperature = doc["temperature"] | 50 ; /// defaut à 50 °
        configFile.close();
      return true;    
  }

  void commande_run(){
          digitalWrite(COOLER, HIGH);
          run=true; 
          logging.Set_log_init("minuteur: start\r\n",true);
  }

   public:bool start_progr() {
      if (AP) { return false; } /// pas de programme en mode AP

      struct tm timeinfo;
      memset(&timeinfo, 0, sizeof(timeinfo));

      if (!getLocalTime(&timeinfo)) {
          Serial.println("Échec récupération heure NTP");
          return false;
      }

      int heures_debut, minutes_debut;
      int heures_fin, minutes_fin;
      sscanf(heure_demarrage, "%d:%d", &heures_debut, &minutes_debut);
      sscanf(heure_arret, "%d:%d", &heures_fin, &minutes_fin);
      
      // si heure_demarrage == heure_arret alors on retourne false
      if (strcmp(heure_demarrage, heure_arret) == 0) {
          return false;
      }
      
      // Conversion en minutes depuis minuit pour faciliter les comparaisons
      int now_minutes = timeinfo.tm_hour * 60 + timeinfo.tm_min;
      int debut_minutes = heures_debut * 60 + minutes_debut;
      int fin_minutes = heures_fin * 60 + minutes_fin;
      
      // Démarrage exact à l'heure programmée
      if (heures_debut == timeinfo.tm_hour && minutes_debut == timeinfo.tm_min && 
          temperature > gDisplayValues.temperature) {
         commande_run();
         return true; 
      }

      // remise en route en cas de reboot et si l'heure est dans la plage (supporte chevauchement minuit)
      bool dans_plage = false;
      if (fin_minutes > debut_minutes) {
          // Plage normale (ex: 08:00 -> 18:00)
          dans_plage = (now_minutes > debut_minutes && now_minutes < fin_minutes);
      } else {
          // Plage qui traverse minuit (ex: 22:00 -> 02:00)
          dans_plage = (now_minutes > debut_minutes || now_minutes < fin_minutes);
      }

      if (dans_plage && temperature > gDisplayValues.temperature) {
        commande_run();
        return true; 
      }

      // protection fuite mémoire 
      if (temperature > 500) {
        savelogs("-- reboot problème de fuite memoire -- ");
        config.restart = true;
      }

      return false; 
    }




/// @brief  stop du programme
/// @return 
public:bool stop_progr() {
  if (AP) { return false; } /// pas de programme en mode AP

  struct tm timeinfo;
  memset(&timeinfo, 0, sizeof(timeinfo));

  if (!getLocalTime(&timeinfo)) {
      Serial.println("Échec récupération heure NTP");
      return false;
  }

  int heures ;
  int minutes;
  /// sécurité temp
  if ( gDisplayValues.temperature >= config.tmax  || gDisplayValues.temperature >= temperature ) { 
    digitalWrite(COOLER, LOW);
    logging.Set_log_init("minuteur: stop temp\r\n",true);
    run=false; 

     // protection flicking
    sscanf(heure_demarrage, "%d:%d", &heures, &minutes);  
    if (heures == timeinfo.tm_hour && minutes == timeinfo.tm_min) {
      delay(7000);
    }
  return true; 
  }
  
  sscanf(heure_arret, "%d:%d", &heures, &minutes);
  if (heures == timeinfo.tm_hour && minutes == timeinfo.tm_min ) {
      logging.Set_log_init("minuteur: stop \r\n",true);
      digitalWrite(COOLER, LOW);
      run=false; 
      return true; 
  }
  return false; 
}

 /// vérification de la conformité de la donnée heure_demarrage[6]; 
 bool check_data(char data[6]){ // NOSONAR
  int heures; 
  int minutes;
  int result = sscanf(data, "%d:%d", &heures, &minutes);
  if (result != 2) {
    Serial.println("Erreur de lecture de l'heure");
    return true;
  }
  if (heures >= 0 && heures <= 23 && minutes >= 0 && minutes <= 59) {
      return false;
    }
  Serial.println("Erreur de lecture de l'heure");
  return true;
 }

};

//// fonction de reboot de l'ESP tous les lundi à  00h00  
void time_reboot() {
  if(getLocalTime( &timeinfo )) {
    if (timeinfo.tm_wday == 1 && timeinfo.tm_hour == 0 && timeinfo.tm_min == 0 && timeinfo.tm_sec <= 15) {
      savelogs("-- Reboot du Lundi matin -- ");
      // ESP.restart();
      config.restart = true;
    }
  }
}


#endif
