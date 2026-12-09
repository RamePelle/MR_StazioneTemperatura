/*
 * ============================================================
 *  MonitorTemperatura.ino  -  FILE PRINCIPALE (RICHIAMA I MODULI)
 * ============================================================
 *  COSA FA:
 *  Contiene solo setup() e loop() e chiama i moduli nell'ordine
 *  giusto. Non ha dettagli tecnici: ognuno e' nel proprio file.
 *
 *  STRUTTURA DEL PROGETTO (cartella "MonitorTemperatura"):
 *
 *    MonitorTemperatura.ino -> questo file
 *    Config.h               -> configurazione generale e interruttori
 *    Stato.h                -> dati condivisi tra i moduli
 *    Sensore.ino            -> collegamento ESP32 <-> DS18B20
 *    GestioneWiFi.ino       -> connessione a un WiFi esistente
 *    AccessPoint.ino        -> ESP32 come access point (hotspot)
 *    ServerWeb.ino          -> pagina web e API JSON
 *    OrarioNTP.ino          -> orario da internet (NTP)
 *    OrarioRTC.ino          -> orario da modulo RTC
 *
 *  SCELTA DEI MODULI:
 *  In Config.h:
 *    USA_ACCESS_POINT  0 = WiFi esistente   1 = Access Point
 *    USA_RTC           0 = orario NTP       1 = orario RTC
 *  Le funzioni reteBegin(), reteAggiorna(), orarioBegin() e
 *  orarioAggiorna() qui sotto scelgono il modulo giusto.
 * ============================================================
 */
//impostazioni e struttura dati condivisi
#include "Config.h"
#include "Stato.h"

static unsigned long ultimoAggiornamento = 0; //static limita a questo file

// ------------------------------------------------------------
//  SCELTA DEL MODULO DI RETE
// ------------------------------------------------------------

static void reteBegin() {
#if USA_ACCESS_POINT
    apBegin();
#else
    wifiBegin();
#endif
}

static void reteAggiorna() {
#if USA_ACCESS_POINT
    apAggiorna();
#else
    wifiAggiorna();
#endif
}

// ------------------------------------------------------------
//  SCELTA DEL MODULO PER L'ORARIO
// ------------------------------------------------------------

static void orarioBegin() {
#if USA_RTC
    rtcBegin();
#else
    ntpBegin();
#endif
}

static void orarioAggiorna() {
#if USA_RTC
    rtcAggiorna();
#else
    ntpAggiorna();
#endif
}

// ------------------------------------------------------------
//  STAMPA SUL MONITOR SERIALE
// ------------------------------------------------------------

static void stampaSeriale() {

    Serial.println("========================");

    if (stato.sensoreConnesso) {
        Serial.print("Temperatura: ");
        Serial.print(stato.temperatura);
        Serial.println(" °C");
    } else {
        Serial.println("Sensore non rilevato!");
    }

    Serial.print("Data e ora: ");
    Serial.println(stato.dataOra);
}

// ------------------------------------------------------------
//  SETUP
// ------------------------------------------------------------

void setup() {

    Serial.begin(115200);

    // LED acceso finche' la rete non e' attiva
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);

    sensoreBegin();     // DS18B20
    reteBegin();        // WiFi esistente oppure Access Point
    orarioBegin();      // NTP oppure RTC
    serverConfigura();  // Pagine web

    Serial.println("Sistema avviato!");
}

// ------------------------------------------------------------
//  LOOP
// ------------------------------------------------------------

void loop() {

    // 1) Controllo della rete (LED e riconnessione)
    reteAggiorna();

    // 2) Se la rete e' attiva: server web e orario
    if (stato.reteAttiva) {

        serverAvvia();

        if (!stato.orarioValido) {
            orarioAggiorna();
        }

        serverGestisci(); //gestisce i client

    } else {

        serverFerma();
    }

    // 3) Lettura temperatura ogni INTERVALLO millisecondi (5000 ms)
    unsigned long adesso = millis();

    if (adesso - ultimoAggiornamento >= INTERVALLO) {

        ultimoAggiornamento = adesso;

        if (stato.reteAttiva) {

            sensoreLeggi();
            orarioAggiorna();
            stampaSeriale();

        } else {

            Serial.println("Rete non attiva.");
        }
    }
}
