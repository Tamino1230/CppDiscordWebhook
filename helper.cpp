
#include <iostream>
#include <string>
//#include <curl/curl.h>

char getUserInputChar(std::string message)
{
    char input;
    std::cout << message;
    std::cin >> input;
    std::cin.ignore();
    //std::cout << "Input: " << input << std::endl;
    return input;
}

bool getConfirmation()
{
    if (getUserInputChar("Do you want to send the message? (y/n): ") == 'y')
    {
        return true;
    }
    return false;
}

bool sendDiscordWebhookMessage(std::string& webhookURL, std::string& jsonData)
{
    // Escape double quotes in JSON data
    std::string escapedJson;
    for (char c : jsonData) {
        if (c == '"') escapedJson += "\\\"";
        else escapedJson += c;
    }

    // Construct the curl command
    std::string command = "curl -H \"Content-Type: application/json\" "
        "-X POST "
        "-d \"" + escapedJson + "\" "
        + webhookURL;

    // Execute the command
    int result = system(command.c_str());

    // Check if the command succeeded
    bool successSend = (result == 0);
    return successSend;
}