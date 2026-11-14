#ifndef DISPLAY_FUNCTIONS
#define DISPLAY_FUNCTIONS

#include "../config/config.h"
#include "functions/appweb.h"
#include "functions/drawFunctions.h"
#include "functions/enphaseFunction.h"
#include "functions/froniusFunction.h"
#include "functions/display.h"

void affichage_normal();
void affichage_autre();
void call_display();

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
extern Config config;

void call_display(){

    #ifdef DEVKIT1
        display.clear();
    #endif
    #ifdef TTGO
        display.fillScreen(0);
    #endif

    #if WIFI_ACTIVE == true
        if (gDisplayValues.currentState == DEVICE_STATE::UP) {

          drawIP();
        } else {
          drawtext10(64, 0, "no Wifi");
        }

    #endif
    // mode info 
    switch (gDisplayValues.option) {
          case 0:
              affichage_normal();
            break;
          case 1:
              affichage_autre();
              drawtext10TTGO(0, 40, "Flip screen", TFT_GREEN);
            break;
          case 2:
              affichage_autre();
              drawtext10TTGO(0, 80, "Switch SCT-013", TFT_GREEN);
            break;
          default:
              affichage_normal();
            break;
    }

}


void affichage_normal(){
// Affichage de l'état de la régulation
                  #ifdef DEVKIT1
                      drawtext10(64, 16, injection_type().c_str());
                  #endif
                  #ifdef TTGO
                        drawtext10(30, 16, injection_type().c_str());
                        display.setTextSize(1);
                        display.setTextColor(TFT_WHITE, TFT_BLACK);
                        display.setTextFont(4);
                        display.setCursor(20, 48, 2);
                        #ifndef POURCENTAGE
                          display.print("Routage (W)");
                        #else
                          display.print("Routage (%)");
                        #endif
                        display.setCursor(160, 48, 2);
                        if (strcmp(config.topic_Shelly,"") == 0 || strcmp(config.topic_Shelly,"none") == 0)   display.print(OLEDPOW);
                        else display.print("Shelly");
                        
                  #endif

                  // affichage de la température du dimmer
                  #ifdef TTGO
                        if (int(gDisplayValues.temperature) != 0) {
                          ////// retrait à 1 décimale après la virgule
                          char buf_float[16];
                          dtostrf(gDisplayValues.temperature, 4, 1, buf_float);
                          if (int(gDisplayValues.temperature) > 40) {
                            drawtext10TTGO(150, 16, buf_float, TFT_GREEN);
                          } else if (int(gDisplayValues.temperature) < 25) {
                            drawtext10TTGO(150, 16, buf_float, TFT_BLUE);
                          } else {
                            drawtext10TTGO(150, 16, buf_float, TFT_WHITE);
                          }
                        }
                  #endif

                  // Affichage des infos de puissance ( sans les virgules )
                  if (gDisplayValues.porteuse == false) {
                    #ifdef DEVKIT1
                      drawtext16(64, 30, OLEDNOSIN);
                    #endif
                    #ifdef TTGO
                      drawtext16(120, 70, OLEDNOSIN);
                    #endif

                    gDisplayValues.dimmer = 0;  /// mise à zero du dimmer par sécurité
                  } else {
                    #ifdef DEVKIT1
                          char buf_watt[16];
                          snprintf(buf_watt, sizeof(buf_watt), "%d W", (int)gDisplayValues.watt);
                          drawtext16(64, 30, buf_watt);
                    #endif
                    #ifdef TTGO
                        char affiche[16];
                        snprintf(affiche, sizeof(affiche), "%d", (int)gDisplayValues.watt);
                        if (gDisplayValues.watt > config.delta) {
                          drawtext16TTGO(120, 70, affiche, TFT_RED);
                        } else if (gDisplayValues.watt < config.deltaneg) {
                          if (gDisplayValues.watt < -999)
                          /// correction dépassement de ligne pour les injections < -1000
                          {
                            drawtext16TTGO(100, 70, affiche, TFT_BLUE);
                          } else {
                            drawtext16TTGO(120, 70, affiche, TFT_BLUE);
                          }

                        } else {
                          drawtext16TTGO(120, 70, affiche, TFT_GREEN);
                        }       
                    #endif
                  }

                  // Affichage des infos du dimmer
                  #ifdef DEVKIT1
                      // Affichage des infos du dimmer
                      char buf_route[16];
                      snprintf(buf_route, sizeof(buf_route), "%d %%", gDisplayValues.puissance_route);
                      drawtext16(64, 48, buf_route);
                      display.display();
                  #endif
                  #ifdef TTGO
                    #ifndef POURCENTAGE
                      if (gDisplayValues.puissance_route < 10000 ) {
                        char buf_pwr[16];
                        snprintf(buf_pwr, sizeof(buf_pwr), "%d", gDisplayValues.puissance_route);
                        drawtext16TTGO(0, 70, buf_pwr, TFT_GREEN);
                        char buf_dim[16];
                        snprintf(buf_dim, sizeof(buf_dim), "%d %%", (int)gDisplayValues.dimmer);
                        drawtext10TTGO(0, 110, buf_dim, TFT_WHITE);
                      }
                      else {
                        drawtext16TTGO(0, 70, "9999", TFT_GREEN);
                      }
                    #else
                      char buf_dim[16];
                      snprintf(buf_dim, sizeof(buf_dim), "%d", (int)gDisplayValues.dimmer);
                      drawtext10TTGO(0, 70, buf_dim, TFT_GREEN);
                      char buf_pwr[16];
                      snprintf(buf_pwr, sizeof(buf_pwr), "%d W", gDisplayValues.puissance_route);
                      drawtext10TTGO(0, 110, buf_pwr, TFT_WHITE);
                    #endif
                  #endif

                  // display Fronius ligne du bas
                  if (configmodule.Fronius_present) {
                    #ifdef DEVKIT1
                          display.setTextAlignment(TEXT_ALIGN_LEFT);
                          display.setFont(ArialMT_Plain_10);
                          char buf_prod[16], buf_conso[16];
                          snprintf(buf_prod, sizeof(buf_prod), "%d", gDisplayValues.Fronius_prod);
                          snprintf(buf_conso, sizeof(buf_conso), "%d", gDisplayValues.Fronius_conso);
                          display.drawString(0, 63, buf_prod);
                          display.drawString(60, 63, buf_conso);
                    #endif
                    #ifdef TTGO
                        display.setCursor(0, 120, 2);
                        display.setTextColor(TFT_WHITE, TFT_BLACK);
                        display.setTextSize(1);
                        display.print("Prod : ");
                        char buf_prod[16];
                        snprintf(buf_prod, sizeof(buf_prod), "%dW", (int)gDisplayValues.Fronius_prod);
                        display.println(buf_prod);
                        display.setCursor(110, 120, 2);
                        display.print("Conso : ");
                        char buf_conso[16];
                        snprintf(buf_conso, sizeof(buf_conso), "%dW", (int)(gDisplayValues.Fronius_prod + gDisplayValues.Fronius_conso));
                        display.println(buf_conso);
                    #endif
                  }

                  // display Enphase ligne du bas
                  if (configmodule.enphase_present) {
                    #ifdef DEVKIT1
                      display.setTextAlignment(TEXT_ALIGN_LEFT);
                      display.setFont(ArialMT_Plain_10);
                      char buf_prod[16], buf_conso[16];
                      snprintf(buf_prod, sizeof(buf_prod), "%d", gDisplayValues.Fronius_prod);
                      snprintf(buf_conso, sizeof(buf_conso), "%d", gDisplayValues.Fronius_conso);
                      display.drawString(0, 63, buf_prod);
                      display.drawString(60, 63, buf_conso);
                    #endif
                    #ifdef TTGO
                        display.setCursor(0, 120, 2);
                        display.setTextColor(TFT_WHITE, TFT_BLACK);
                        display.setTextSize(1);
                        display.print("Prod : ");
                        char buf_prod[16];
                        snprintf(buf_prod, sizeof(buf_prod), "%dW", (int)gDisplayValues.Fronius_prod);
                        display.println(buf_prod);

                        display.setCursor(110, 120, 2);
                        if (strcmp(configmodule.envoy, "R") == 0) {
                          display.print("Today : ");
                          char buf_conso[16];
                          snprintf(buf_conso, sizeof(buf_conso), "%dWh", (int)gDisplayValues.Fronius_conso);
                          display.println(buf_conso);
                        } else {
                          // 20220616 - multinet : affichage de la conso total de la maison
                          display.print("Total conso : ");
                          char buf_tot[16];
                          snprintf(buf_tot, sizeof(buf_tot), "%dW", (int)gDisplayValues.Fronius_totalconso);
                          display.println(buf_tot);
                        }
                    #endif
                  }
}

void affichage_autre(){
   drawtext10TTGO(0, 40, "Flip screen", TFT_WHITE);
   drawtext10TTGO(0, 80, "Switch SCT-013", TFT_WHITE);
}

#endif