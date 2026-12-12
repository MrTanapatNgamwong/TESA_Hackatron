#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

#include "secrets.h"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

unsigned long lastTime = 0;
const unsigned long interval = 1000;

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // สำหรับการทดลอง
  client.setInsecure();

  Serial.println("Telegram Bot Ready!");
}

void loop() {

  if (millis() - lastTime > interval) {

    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages) {

      Serial.println("New message received!");

      for (int i = 0; i < numNewMessages; i++) {

        String chat_id = bot.messages[i].chat_id;
        String text = bot.messages[i].text;

        Serial.println("Chat ID: " + chat_id);
        Serial.println("Message: " + text);

        if (text == "/start") {

          bot.sendMessage(
            chat_id,
            "Hello from ESP8266!",
            ""
          );

        } else if (text == "/hello") {

          bot.sendMessage(
            chat_id,
            "Hello Tanapat!",
            ""
          );

        } else {

          bot.sendMessage(
            chat_id,
            "You said: " + text,
            ""
          );
        }
      }

      numNewMessages =
        bot.getUpdates(bot.last_message_received + 1);
    }

    lastTime = millis();
  }
}
