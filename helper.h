#pragma once

#include <iostream>

char getUserInputChar(std::string message);
bool getConfirmation();
bool sendDiscordWebhookMessage(std::string& webhookURL, std::string& jsonData);