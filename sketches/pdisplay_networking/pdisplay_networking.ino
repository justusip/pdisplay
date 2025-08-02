
#include <ArduinoJson.h>
#include <Arduino.h>

#include <WiFi.h>
#include <WiFiMulti.h>

#include <HTTPClient.h>

#define USE_SERIAL Serial

WiFiMulti wifiMulti;

void setup() {

    USE_SERIAL.begin(115200);

    USE_SERIAL.println();
    USE_SERIAL.println();
    USE_SERIAL.println();

    for(uint8_t t = 4; t > 0; t--) {
        USE_SERIAL.printf("[SETUP] WAIT %d...\n", t);
        USE_SERIAL.flush();
        delay(1000);
    }

    wifiMulti.addAP("Superman", "ji020717");

}

HTTPClient http;

void fetch() {
    USE_SERIAL.print("[HTTP] begin...\n");
    http.begin("https://data.weather.gov.hk/weatherAPI/opendata/weather.php?dataType=rhrread");

    USE_SERIAL.print("[HTTP] GET...\n");
    int httpCode = http.GET();

    // httpCode will be negative on error
    if(httpCode > 0) {
        // HTTP header has been send and Server response header has been handled
        USE_SERIAL.printf("[HTTP] GET... code: %d\n", httpCode);

        // file found at server
        if(httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            USE_SERIAL.println(payload);

            DynamicJsonDocument doc(8192);
            deserializeJson(doc, payload);

            USE_SERIAL.printf("%d\n", doc["temperature"]["data"][0]["value"].as<int>());
        }
    } else {
        USE_SERIAL.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
}

void loop() {
    if((wifiMulti.run() == WL_CONNECTED)) {


        http.end();
    }

    delay(60 * 1000);
}
