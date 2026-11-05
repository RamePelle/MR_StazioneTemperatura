# MR_StazioneTemperatura
Progetto di TPSIT per una stazione di rilevazione di temperatura utilizzando l'ESP32 come microcontrollore e un DS18B20 come sensore di temperature.
Scegliamo una comunicazione WiFi (integrato nel microcontrollore), come rilevatore di data e ora abbiamo un NTP o RTC.
1) Collegamento microcontrollore ESP32 con sensore DS18B20
   Per prima cosa colleghiamo i pin del sensore con quelli del microcontrollore
   GND microcontrollore---- GND sensore (-),
   3.3V microcontrollor---- Vcc sensore (pin nel centro),
   D4 microcontrollore---- Segnale del sensore (S),
   Dopo ciò abbiamo installato il driver del microcontrollore ESP32 e abbiamo preso un cavo USB-A USB-C
   Successivamente installiamole librerie OneWire e DallasTemperature sull'arduino ide e colleghiamo il microcontrollore al computer.
   Poi abbiamo selezionato la porta corretta e abbiamo verificato che l'output della temperatura rilevata è corretto.
2)
  
