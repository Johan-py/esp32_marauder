#include "../include/logger.h"
#include <ArduinoJson.h>

std::vector<String> logs;

void addLog(String msg)
{
    if(logs.size() >= 50)
        logs.erase(logs.begin());

    logs.push_back(msg);
}

String getLogsJson()
{
    JsonDocument doc;

    JsonArray arr =
        doc["logs"].to<JsonArray>();

    for(auto &log : logs)
        arr.add(log);

    String output;

    serializeJson(doc, output);

    return output;
}