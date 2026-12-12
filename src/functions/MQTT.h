#ifndef MQTT_SENSORS
#define MQTT_SENSORS

#include <Arduino.h>
#ifndef LIGHT_FIRMWARE
// #include <PubSubClient.h>
// #include <AsyncMqttClient.h>
#include <espMqttClientAsync.h>
#include "functions/ha.h"

extern Configmodule configmodule; 
extern Mqtt configmqtt; 
extern Dallas dallas; 

extern MQTT device_dimmer;
extern MQTT device_routed;
extern MQTT device_dimmer_power;
extern MQTT device_routeur; 
extern MQTT device_grid;
extern MQTT device_inject;
extern MQTT compteur_inject;
extern MQTT compteur_grid;
extern MQTT switch_1;
extern MQTT switch_2;
extern MQTT temperature;
extern MQTT device_alarm_temp;
extern MQTT device_charge1;
extern MQTT device_charge2;
extern MQTT device_charge3;
extern MQTT compteur_route;
extern MQTT compteur_force;


#ifdef HARDWARE_MOD
        extern MQTT power_factor;
        extern MQTT power_vrms;
        extern MQTT power_irms;
        extern MQTT power_apparent;
#endif

void init_MQTT_sensor(){
        device_dimmer.Set_default_entity_id("dimmer");
        device_dimmer.Set_retain_flag(true);

        device_routed.Set_default_entity_id("dimmer_power");
        device_routed.Set_retain_flag(true);

        device_dimmer_power.Set_default_entity_id("device_dimmer_power");
        device_dimmer_power.Set_retain_flag(true);

        device_routeur.Set_default_entity_id("power");
        device_routeur.Set_retain_flag(true);

        device_grid.Set_default_entity_id("grid");
        device_grid.Set_retain_flag(true);

        device_inject.Set_default_entity_id("inject");
        device_inject.Set_retain_flag(true);

        compteur_grid.Set_default_entity_id("grid_Wh");
        compteur_grid.Set_retain_flag(true);

        compteur_inject.Set_default_entity_id("inject_Wh");
        compteur_inject.Set_retain_flag(true);

        compteur_route.Set_default_entity_id("route_Wh");
        compteur_route.Set_retain_flag(true);
        compteur_force.Set_default_entity_id("force_Wh");
        compteur_force.Set_retain_flag(true);

        temperature.Set_default_entity_id("temperature");
        temperature.Set_retain_flag(true);

        switch_1.Set_default_entity_id("relay1");
        switch_1.Set_retain_flag(true);

        switch_2.Set_default_entity_id("relay2");
        switch_2.Set_retain_flag(true);

        device_alarm_temp.Set_default_entity_id("alarm_temp");
        device_alarm_temp.Set_retain_flag(true);

        device_charge1.Set_default_entity_id("charge1");
        device_charge1.Set_retain_flag(true);

        device_charge2.Set_default_entity_id("charge2");
        device_charge2.Set_retain_flag(true);

        device_charge3.Set_default_entity_id("charge3");
        device_charge3.Set_retain_flag(true);

        // compteur_inject.send(String("0"));
        // compteur_grid.send(String("0"));
        // device_charge1.send(String(config.charge1));
        // device_charge2.send(String(config.charge2));
        // device_charge3.send(String(config.charge3));

        #ifdef HARDWARE_MOD
                power_factor.Set_default_entity_id("PowerFactor");
                power_factor.Set_retain_flag(true);
                power_vrms.Set_default_entity_id("Vrms");
                power_vrms.Set_retain_flag(true);
                power_irms.Set_default_entity_id("Irms");
                power_irms.Set_retain_flag(true);
                power_apparent.Set_default_entity_id("ApparentPower");
                power_apparent.Set_retain_flag(true);
        #endif

}



void HA_discover(){
        if (configmqtt.HA){
        device_routeur.HA_discovery();
        device_dimmer.HA_discovery();
        device_routed.HA_discovery();
        device_grid.HA_discovery();
        device_inject.HA_discovery();
        compteur_inject.HA_discovery();
        compteur_grid.HA_discovery();
        switch_1.HA_discovery(); 
        switch_2.HA_discovery(); 
        device_charge1.HA_discovery(); 
        device_charge2.HA_discovery(); 
        device_charge3.HA_discovery(); 
        compteur_route.HA_discovery(); 
        compteur_force.HA_discovery();

        if (config.dimmerlocal) {device_dimmer_power.HA_discovery();}
        #ifdef HARDWARE_MOD
                if (configmqtt.HA){
                        power_factor.HA_discovery();
                        power_vrms.HA_discovery();
                        power_irms.HA_discovery();
                        power_apparent.HA_discovery();
                }
                
        #endif
        
        // compteur_inject.send(String("0"));
        // compteur_grid.send(String("0"));
        device_charge1.send(String(config.charge1));
        device_charge2.send(String(config.charge2));
        device_charge3.send(String(config.charge3));
        
        if (dallas.detect) {
                temperature.HA_discovery();
                device_alarm_temp.HA_discovery();
                discovery_temp = true;
        } else {
                discovery_temp = false;
        }
        }
}

void init_HA_sensor(){
        // init_MQTT_sensor();
        device_dimmer.Set_name("Consigne");
        // device_dimmer.Set_default_entity_id("dimmer");
        device_dimmer.Set_unit_of_meas("%");
        device_dimmer.Set_stat_cla("measurement");
        device_dimmer.Set_dev_cla("power_factor"); // fix is using native unit of measurement '%' which is not a valid unit for the device class ('power') it is using
        device_dimmer.Set_icon("mdi:percent");
        device_dimmer.Set_entity_type("sensor");
        // device_dimmer.Set_retain_flag(true);
        // device_dimmer.Set_expire_after(true);
        
        device_routed.Set_name("Puissance routée");
        // device_routed.Set_default_entity_id("dimmer_power");
        device_routed.Set_unit_of_meas("W");
        device_routed.Set_stat_cla("measurement");
        device_routed.Set_dev_cla("power"); // fix is using native unit of measurement '%' which is not a valid unit for the device class ('power') it is using
        // device_routed.Set_icon("mdi:percent");
        device_routed.Set_entity_type("sensor");
        // device_routed.Set_retain_flag(true);
        // device_routed.Set_expire_after(true);

        device_routeur.Set_name("Puissance");
        // device_routeur.Set_default_entity_id("power");
        device_routeur.Set_unit_of_meas("W");
        device_routeur.Set_stat_cla("measurement");
        device_routeur.Set_dev_cla("power");
        device_routeur.Set_entity_type("sensor");
        // device_routeur.Set_retain_flag(true);
        // device_routeur.Set_expire_after(true);

        device_grid.Set_name("Soutirage");
        // device_grid.Set_default_entity_id("grid");
        device_grid.Set_unit_of_meas("W");
        device_grid.Set_stat_cla("measurement");
        device_grid.Set_dev_cla("power");
        device_grid.Set_entity_type("sensor");
        // device_grid.Set_retain_flag(true);
        // device_grid.Set_expire_after(true);


        device_inject.Set_name("Injection");
        // device_inject.Set_default_entity_id("inject");
        device_inject.Set_unit_of_meas("W");
        device_inject.Set_stat_cla("measurement");
        device_inject.Set_dev_cla("power");
        device_inject.Set_entity_type("sensor");
        // device_inject.Set_retain_flag(true);
        // device_inject.Set_expire_after(true);

        compteur_grid.Set_name("Compteur soutirage");
        // compteur_grid.Set_default_entity_id("grid_Wh");
        compteur_grid.Set_unit_of_meas("Wh");
        compteur_grid.Set_stat_cla("total_increasing");
        compteur_grid.Set_dev_cla("energy");
        compteur_grid.Set_entity_type("sensor");
        // compteur_grid.Set_retain_flag(true);
        // compteur_grid.Set_expire_after(true);

        compteur_inject.Set_name("Compteur injection");
        // compteur_inject.Set_default_entity_id("inject_Wh");
        compteur_inject.Set_unit_of_meas("Wh");
        compteur_inject.Set_stat_cla("total_increasing");
        compteur_inject.Set_dev_cla("energy");      
        compteur_inject.Set_entity_type("sensor");
        // compteur_inject.Set_retain_flag(true);
        // compteur_inject.Set_expire_after(true);

        compteur_route.Set_name("Compteur routage");
        // compteur_route.Set_default_entity_id("grid_Wh");
        compteur_route.Set_unit_of_meas("Wh");
        compteur_route.Set_stat_cla("total_increasing");
        compteur_route.Set_dev_cla("energy");
        compteur_route.Set_entity_type("sensor");

        compteur_force.Set_name("Compteur forcé");
        compteur_force.Set_unit_of_meas("Wh");
        compteur_force.Set_stat_cla("total_increasing");
        compteur_force.Set_dev_cla("energy");
        compteur_force.Set_entity_type("sensor");
        // compteur_grid.Set_retain_flag(true);
        // compteur_grid.Set_expire_after(true);
        
        temperature.Set_name("Température");
        // temperature.Set_default_entity_id("temperature");
        temperature.Set_dev_cla("temperature"); 
        temperature.Set_unit_of_meas("°C");
        temperature.Set_stat_cla("measurement");
        temperature.Set_entity_type("sensor");
        // temperature.Set_retain_flag(true);
        // temperature.Set_expire_after(true);

        switch_1.Set_name("Relais 1");
        // switch_1.Set_default_entity_id("relay1");
        switch_1.Set_entity_type("switch");
        switch_1.Set_retain_flag(true);
        switch_1.Set_retain(true);
        // switch_1.Set_expire_after(true);


        switch_2.Set_name("Relais 2");
        // switch_2.Set_default_entity_id("relay2");
        switch_2.Set_entity_type("switch");
        switch_2.Set_retain_flag(true);
        switch_2.Set_retain(true);
        // switch_2.Set_expire_after(true);

        device_alarm_temp.Set_name("Surchauffe");
        // device_alarm_temp.Set_default_entity_id("alarm_temp");
        device_alarm_temp.Set_entity_type("binary_sensor");
        device_alarm_temp.Set_dev_cla("problem");
        device_alarm_temp.Set_retain_flag(true);
        // device_alarm_temp.Set_expire_after(true);


        device_charge1.Set_name("Charge1");
        device_charge1.Set_entity_type("number");
        device_charge1.Set_entity_category("config");
        device_charge1.Set_entity_valuemin("0");
        device_charge1.Set_entity_valuemax("5000"); 
        device_charge1.Set_entity_valuestep("100");
        device_charge1.Set_unit_of_meas("W");
        device_charge1.Set_retain(true);
        // device_charge1.Set_expire_after(true);

        device_charge2.Set_name("Charge2");
        device_charge2.Set_entity_type("number");
        device_charge2.Set_entity_category("config");
        device_charge2.Set_entity_valuemin("0");
        device_charge2.Set_entity_valuemax("5000"); 
        device_charge2.Set_entity_valuestep("100");
        device_charge2.Set_unit_of_meas("W");
        device_charge2.Set_retain(true);
        // device_charge2.Set_expire_after(true);

        device_charge3.Set_name("Charge3");
        device_charge3.Set_entity_type("number");
        device_charge3.Set_entity_category("config");
        device_charge3.Set_entity_valuemin("0");
        device_charge3.Set_entity_valuemax("5000"); 
        device_charge3.Set_entity_valuestep("100");
        device_charge3.Set_unit_of_meas("W");
        device_charge3.Set_retain(true);
        // device_charge3.Set_expire_after(true);
        #ifdef HARDWARE_MOD

                power_factor.Set_name("Facteur de puissance");
                // power_factor.Set_default_entity_id("PowerFactor");
                // Pas d'unité '%' : PowerFactor est exprimé entre 0.00 et 1.00
                power_factor.Set_stat_cla("measurement");
                power_factor.Set_dev_cla("power_factor");
                power_factor.Set_entity_type("sensor");
                power_factor.Set_icon("mdi:sine-wave");
                // power_factor.Set_retain_flag(true);
                // power_factor.Set_expire_after(true);

                power_vrms.Set_name("Tension RMS");
                // power_vrms.Set_default_entity_id("Vrms");
                power_vrms.Set_unit_of_meas("V");
                power_vrms.Set_stat_cla("measurement");
                power_vrms.Set_dev_cla("voltage");
                power_vrms.Set_entity_type("sensor");
                // power_vrms.Set_retain_flag(true);
                // power_vrms.Set_expire_after(true);

                power_irms.Set_name("Intensité RMS");
                // power_irms.Set_default_entity_id("Irms");
                power_irms.Set_unit_of_meas("A");
                power_irms.Set_stat_cla("measurement");
                power_irms.Set_dev_cla("current");
                power_irms.Set_entity_type("sensor");
                // power_irms.Set_retain_flag(true);
                // power_irms.Set_expire_after(true);

                power_apparent.Set_name("Puissance apparente");
                // power_apparent.Set_default_entity_id("ApparentPower");
                power_apparent.Set_unit_of_meas("VA");
                power_apparent.Set_stat_cla("measurement");
                power_apparent.Set_dev_cla("apparent_power");
                power_apparent.Set_entity_type("sensor");
                // power_apparent.Set_retain_flag(true);
                // power_apparent.Set_expire_after(true);
        #endif

        if (config.dimmerlocal) {
                device_dimmer_power.Set_name("Puissance dimmer local");
                // device_dimmer_power.Set_default_entity_id("dimmer_power");
                device_dimmer_power.Set_unit_of_meas("W");
                device_dimmer_power.Set_stat_cla("measurement");
                device_dimmer_power.Set_dev_cla("power"); // fix is using native unit of measurement '%' which is not a valid unit for the device class ('power') it is using
                // device_dimmer_power.Set_icon("mdi:percent");
                device_dimmer_power.Set_entity_type("sensor");
                // device_dimmer_power.Set_retain_flag(true);
                // device_dimmer_power.Set_expire_after(true);
        }
}

// String stringBoolMQTT(bool mybool){
// String truefalse = "true";
// if (mybool == false ) {truefalse = "false";}
// return String(truefalse);
// }


#endif
#endif