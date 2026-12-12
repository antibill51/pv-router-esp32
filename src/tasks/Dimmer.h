#ifndef TASK_DIMMER
#define TASK_DIMMER

    #include <Arduino.h>
    #include "../config/config.h"
    #include "../config/enums.h"
    #include "../functions/dimmerFunction.h"


extern HTTPClient http;

extern DisplayValues gDisplayValues;
extern  Config config;
extern dimmerLamp dimmer1; 
extern Dallas dallas;


/**
 * Task: Modifier le dimmer en fonction de la production
 * 
 * récupère les informations, conso ou injection et fait varier le dimmer en conséquence
 * 
 */
int get_dimmer_child_power (){
    /// récupération de la puissance du dimmer enfant en http
    // si config.dimmer = none ou vide alors pas de dimmer enfant
    if (( strcmp(config.dimmer,"none") == 0 ) || ( strcmp(config.dimmer,"") == 0 ) || ( strcmp(config.dimmer,"0.0.0.0") == 0 )) { 
        return 0;
    }
    int Ptotal_read = -1;
    http.begin("http://" + String(config.dimmer) + "/state");
    http.setTimeout(2000); // 2 secondes timeout   
    int httpResponseCode = http.GET();
        
    if (httpResponseCode == 200) {
        String dimmerstate = http.getString();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, dimmerstate);
        if (error) {
            Serial.print(F("get_dimmer_child_power() failed: "));
            logging.Set_log_init("get_dimmer_child_power() failed: \r\n",true);
            Serial.println(error.c_str());
        } else {
            Ptotal_read = doc["Ptotal"] | 0;
            // Fusion: lecture temperature du dimmer distant si pas de sonde dallas locale
            if (!dallas.detect && doc.containsKey("temperature")) {
                gDisplayValues.temperature = doc["temperature"].as<String>().toFloat();
            }
        }
    }
    http.end(); // Fermeture systematique du socket HTTP pour eviter toute fuite
    return Ptotal_read;
}
extern Memory task_mem; 

void updateDimmer(void * parameter){
  for (;;){
  if (ota_in_progress) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    continue;
  }
  gDisplayValues.task = true;
#if WIFI_ACTIVE == true
    /// application de la consigne de puissance uniquement si le minuteur n'est pas actif et que la dallas n'est pas perdu
    if (!programme.run && !dallas.lost ) {
        DEBUG_PRINTLN("------- dimmer.h " + String(__LINE__) + " -----------");
        dimmer();
    }
    
   
    #ifndef POURCENTAGE
        int local_power = 0 ;
        int child_power = 0 ;
    // si dimmer local alors calcul de puissance routée 
        local_power =  unified_dimmer.get_power() * config.charge/100; // watts
    
    // si dimmer distant alors calcul de puissance routée (ne pas écraser en cas d'erreur HTTP)
    bool child_ok = true;
    if ( strcmp(config.dimmer,"") != 0 && strcmp(config.dimmer,"none") != 0 && strcmp(config.dimmer,"0.0.0.0") != 0 ) {  
        child_power = get_dimmer_child_power();  // watts, ou -1 si erreur HTTP/JSON
        if (child_power < 0) {
            child_ok = false;
        }
    }

    if (child_ok) {
        gDisplayValues.puissance_route = local_power + child_power;

        /// Actualisation de gDisplayValues.dimmer à chaque requêtage du dimmer enfant
        gDisplayValues.dimmer = (config.charge > 0) ? (gDisplayValues.puissance_route * 100 / config.charge) : 0;
    }

        #else
            gDisplayValues.puissance_route = config.charge * gDisplayValues.dimmer/100; // watts
        #endif
    
#endif


    gDisplayValues.task = false;
    task_mem.task_updateDimmer = uxTaskGetStackHighWaterMark(NULL);
    // Cycle 2s pour améliorer la réactivité de régulation
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
#endif