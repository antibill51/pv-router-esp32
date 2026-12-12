#ifndef ENERGY_FUNCTIONS
  #define ENERGY_FUNCTIONS

  #include "../config/enums.h"
  #include "../config/config.h"

extern DisplayValues gDisplayValues;
extern Config config; 
extern Logs logging;


  // ***********************************
  // ** recherche du point 0. temps 20 ms max ... 
  // ***********************************
  unsigned long startMillis,stopMillis;
  int middle_debug ; 



  // ***********************************
  // ** boucle de syncho temps
  // ***********************************

  void rt_loop (unsigned long startmicro, unsigned long timer )
  {
    while ( (unsigned long)(micros() - startmicro) < timer )
      {
      delayMicroseconds(3);  // J'ai lu qu'en dessous de 3, les délais ne sont pas respectés.
      }
  }

  #ifndef HARDWARE_MOD
  void front() {
    int Watchdog=0 ;  
    gDisplayValues.porteuse = true; 
    int margin = 0; /// 0 marge de bruit de fond  en lecture ( si pb ) 
    // recherche demi ondulation
    while ( adc1_get_raw((adc1_channel_t)5) > margin  ) { 
      delayMicroseconds (3);
      Watchdog++;
      if ( Watchdog > 2500  ) {  Serial.print(NO_SYNC); gDisplayValues.porteuse = false; break; } 

    }

  Watchdog=0 ; 
  // recherche d'un 0
  
  while ( adc1_get_raw((adc1_channel_t)5) == margin  ) {
  delayMicroseconds (3);  
    Watchdog++;
    if ( Watchdog > 2500  ) {  Serial.println(NO_SYNC); gDisplayValues.porteuse = false ; break;}  
	}
    
}


// ***********************************
// recherche d'un niveau d'injection
// ***********************************
int middle = 0;
int middle_count = 0; 
int start = 0 ;

constexpr const int nbmesure = 72 ; /// nombre de mesure par ondulation
constexpr const int nombre_cycle  = 8 ; /// nombre de cycle pour affiner la mesure
const int freqmesure = nbmesure*(nombre_cycle+1) ;  // nombre total de mesures
int tableau[freqmesure]; // mesure ADC Ampères // NOSONAR
int porteuse[freqmesure]; // mesure ADC Volts // NOSONAR
// int middle_debug ; 
// int positive_debug ; 

    void injection2(){ 

double temp_read ; 

  double sigma_read = 0 ; 

  int zero =0; 
  double positive = 0 ; 

  int loop = 0;  int inter=0;
  
  double wait_time = 277.77 ; //  --> 1/50Hz -> /2 -> 10ms --> 18 mesures --> 555 us 
  unsigned long startMillis; 
  unsigned long stopMillis;

    front();  ///synchro porteuse.
    delay (15);
    startMillis = micros();   // 0ms 

///// construction du tableau de mesures  /////
while (loop < freqmesure  ) {
    tableau[loop] =  adc1_get_raw((adc1_channel_t)4);
    porteuse[loop] =  adc1_get_raw((adc1_channel_t)5);
    sigma_read += tableau[loop]; 
 
 
   loop ++; 
 
   rt_loop( startMillis, wait_time*loop ) ; // attend le prochain top temps de mesure ( 277us * loop )
   
  }
  ///// fin  construction du tableau de mesures  /////

// 20ms * nombre de cycles plus un certain nombre et le tout sur 8 cycles --> 160ms interessante pour 180 ms collectée 
stopMillis = micros();  

    // début des calculs 

    sigma_read = ( sigma_read / ( loop ) ) ;  /// calcul du sigma ( la valeur moyenne ), ne marche bien que dans le cas d'une ondulation symétrique. A voir si nouvelle méthode de calcul. ( valeur théorique : 2047 -> vcc/2)
    int start=0; 
    int end=0; // utile pour calcul half automatique



/// synchronisation sur la porteuse 
for(int i = 2; i < loop; i++)
{
  if ( start == 0 && porteuse[i] > 15 && porteuse[i-1] > 5) {  // on détecte le front montant de la porteuse ( seuil à 15 ) et on vérifie que la valeur précédente est bien en dessous de 5 ( pour éviter les fausses détections ) - modif 03/08/2026
    start = (i-1) ; 
    break;
  } 
}   /// stable sur la carte din entre 18 et 21 


// int phi = config.cosphi ;
// if (phi > start ) { phi = start ; }
// 14 mesures de retard pour phi de 0.90 ( .451rad / (2Pi/72 ) ) 
// 8 pour cosphi ) 

    for (int j = 0 ; j < nombre_cycle   ; j++) 
    {
      #ifndef HALF_AUTO
        int phi = config.cosphi ;
        if (phi > start ) { half = start ; } // renommage phi en half, plus parlant a mon sens. Peut être modifier également dans l'interface web?

      #else
        for(int i =(0 +(j*nbmesure)); i < (nbmesure+(j*nbmesure)); i++) {
          if ( porteuse[i] !=0  && start == 0 ) {start =( i - (j*nbmesure)) ;} // possibilité d'ajouter à start une valeur (exemple 1) a définir dans l'interface web
          if ( porteuse[i] ==0 && start != 0 && end == 0 ) {end = (i -(j*nbmesure)) ;}  // possibilité de soustraire à stop une valeur (exemple 1) a définir dans l'interface web
        }
        half = (nbmesure/2) - ( end - start );   
      #endif

      for(int i = (start - half ) ; i < ( start + nbmesure - half )  ; i++)
      {
        if ( i <  ( start + ( nbmesure / 2 ) - half ) ) { // Je n'utilise plus cette méthode de calcul (HARDWARE_MOD) mais je me demande si half ne devrait pas lui aussi être divié par 2? 
        temp_read = (tableau[i+(j*nbmesure)]-sigma_read) ; 
        positive += temp_read  ; 
            if ( tableau[i+(j*nbmesure)] < 5 ) { zero ++ ;}    //détection des zeros ( prise débranchée )
        }
        else {
        temp_read = (sigma_read-tableau[i+(j*nbmesure)]) ; 
        positive += temp_read ; 
            if ( tableau[i+(j*nbmesure)] < 5 ) { zero ++ ;}  //détection des zeros ( prise débranchée )
        }
      }
    }



/// A vide j'ai 20 ou -20 environ en fonction de comment est connecté la prise.



// info int base_offset = 15; offset du à la sonde et au montage ( composante continue mal filtrée) pour offset = 0 il faut mettre un condensateur de 10µF en //parallèle sur la sonde  (testé aussi avec 3.3µF)

int base_offset = 0; // ( testé sur 3 sondes différentes à vide )  --> la base d'offset change de sens en fonction de la phase de la prise
positive = ( ( positive * config.voltage  ) / ( config.facteur * nombre_cycle * 230  ) )   ;  
/// correction pour l'offset en fonction de comment est branchée la pince


logging.clean_log_init();
if ( zero > 75 ) { 
  if (logging.sct) {    
    logging.Set_log_init("--> SCT013 Prob not connected  ?\r\n");
    logging.sct = false; }
}



bool nolog =false; 
if (nolog) {
Serial.println("fin tableau");

Serial.println("middle");

Serial.println(sigma_read);
Serial.println(start);
Serial.println(int(positive)) ;
Serial.println("valeur 20");
Serial.println(tableau[19]);
Serial.println(tableau[20]);
Serial.println(tableau[21]);

}
middle_debug= sigma_read; 



// correction sonde SCT
if ( config.polarity == true ) { 
  positive = ( ( positive + base_offset ) * config.SCT_13 / 30 + config.offset )  ; 
  }
else {
positive = -( ( positive - base_offset )* config.SCT_13 / 30 + config.offset )  ;
}

gDisplayValues.watt = int( positive ) ; 


}

  #else
    void frontmod(){
      long sum_value0 = 0;
      constexpr int samples_v0 = 8;
      for (int i = 0; i < samples_v0; i++) {
        sum_value0 += adc1_get_raw((adc1_channel_t)3); // Mean value. Should be at 3.3V/2
      }
      float temp_value0 = (float)sum_value0 / samples_v0;
      value0 = value0 + PHASECAL * (temp_value0 - value0); // Lissage en float (pas de troncature)

      gDisplayValues.porteuse = true;
    }

    void injection3(){ 
    if (adcMutex != NULL && xSemaphoreTake(adcMutex, pdMS_TO_TICKS(300)) != pdTRUE) {
      return;
    }

    const int base_offset = 0;
    double temp_read;
    double temp_tension;
    unsigned int crossCount = 0;
    unsigned int numberOfSamples = 0;
    const int nombre_cycle = 8; /// nombre de cycle pour affiner la mesure
    const double ZC_HYST = 15.0; // hystérésis anti-bruit ADC autour du passage par zéro

    const double wait_time = 277.77; // 1/50Hz / 72 mesures = 277.77 us
    unsigned long startMicros;
    unsigned long loopStartMs = millis();

    int vcrossState = 0; // -1 négatif, +1 positif, 0 indéterminé

    double Irms_temp = 0.0;
    double Vrms_temp = 0.0;
    double PW_temp = 0.0;

    frontmod();

    startMicros = micros();
    bool timedOut = false;
    while (crossCount <= (unsigned int)(nombre_cycle * 2))
    {
      if ((millis() - loopStartMs) > (unsigned long)timeout) {
        timedOut = true;
        break;
      }

      temp_read = (double)adc1_get_raw((adc1_channel_t)4) - (double)value0;
      temp_tension = (double)adc1_get_raw((adc1_channel_t)5) - (double)value0;

      // Détection passage par zéro avec hystérésis
      int newState = vcrossState;
      if (temp_tension > ZC_HYST) {
        newState = 1;
      } else if (temp_tension < -ZC_HYST) {
        newState = -1;
      }

      if (newState != 0) {
        if (vcrossState != 0 && newState != vcrossState) {
          crossCount++;
          if (crossCount == 1) {
            numberOfSamples = 0;
            startMicros = micros();
          }
        }
        vcrossState = newState;
      }

      if (crossCount > 0 && crossCount <= (unsigned int)(nombre_cycle * 2)) {
        numberOfSamples++;
        if (config.facteur != 0.0) {
          temp_read = temp_read / config.facteur;
        }
        Irms_temp += sq(temp_read);

        if (config.voltage != 0.0) {
          temp_tension = temp_tension / config.voltage;
        }
        Vrms_temp += sq(temp_tension);

        PW_temp += temp_tension * temp_read;
      }

      if (crossCount == 0) {
        delayMicroseconds(100);
      } else {
        rt_loop(startMicros, (unsigned long)(wait_time * numberOfSamples));
      }
    }

    if (adcMutex != NULL) {
      xSemaphoreGive(adcMutex);
    }

    if (timedOut || numberOfSamples < 10) {
      gDisplayValues.porteuse = false;
      Vrms = 0.0;
      Irms = 0.0;
      PVA = 0.0f;
      PW = 0.0;
      PowerFactor = 0.0f;
      gDisplayValues.watt = 0;
      return;
    }

    Vrms_temp = sqrt(Vrms_temp / (double)numberOfSamples);
    if (!isnan(Vrms_temp) && !isinf(Vrms_temp)) {
      Vrms = VrmsOLD + PHASECAL * (Vrms_temp - VrmsOLD);
      VrmsOLD = (float)Vrms;
    }

    double sctRatio = (double)config.SCT_13 / 30.0;
    Irms = sqrt(Irms_temp / (double)numberOfSamples) * sctRatio;

    PVA = floor(Vrms * Irms);

    PW = (PW_temp / (double)numberOfSamples);
    if (config.polarity == true) {
      PW = ((PW + base_offset) * sctRatio + config.offset);
    } else {
      PW = -((PW - base_offset) * sctRatio + config.offset);
    }

    if (PVA > 0.0f) {
      float pf = floor(100.0 * fabs(PW) / (double)PVA) / 100.0;
      if (pf > 1.0f) pf = 1.0f;
      if (pf < 0.0f) pf = 0.0f;
      PowerFactor = pf;
    } else {
      PowerFactor = 0.0f;
    }

    middle_debug = (int)value0;
    gDisplayValues.watt = int(PW);
    }
  #endif

#endif