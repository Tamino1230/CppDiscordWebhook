// CppDiscordWebhook.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
//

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


int main()
{
	std::string webhookURL = "https://discord.com/api/webhooks/webhook-id/webhook-token";
    std::string jsonData = R"({"content": "Hello!"})";

    bool sending = getConfirmation();
    if (sending == true)
    {
        bool success = sendDiscordWebhookMessage(webhookURL, jsonData);
        if (!success)
        {
            std::cout << "Message was not send successfully" << std::endl;
            return -1;
        }
        std::cout << "Message was send successfully!" << std::endl;
        //std::cout << "Sending: " << sending << std::endl;
        return 0;
    }
    std::cout << "Message was not send!" << std::endl;
    return 0;
}

// Programm ausführen: STRG+F5 oder Menüeintrag "Debuggen" > "Starten ohne Debuggen starten"
// Programm debuggen: F5 oder "Debuggen" > Menü "Debuggen starten"

// Tipps für den Einstieg: 
//   1. Verwenden Sie das Projektmappen-Explorer-Fenster zum Hinzufügen/Verwalten von Dateien.
//   2. Verwenden Sie das Team Explorer-Fenster zum Herstellen einer Verbindung mit der Quellcodeverwaltung.
//   3. Verwenden Sie das Ausgabefenster, um die Buildausgabe und andere Nachrichten anzuzeigen.
//   4. Verwenden Sie das Fenster "Fehlerliste", um Fehler anzuzeigen.
//   5. Wechseln Sie zu "Projekt" > "Neues Element hinzufügen", um neue Codedateien zu erstellen, bzw. zu "Projekt" > "Vorhandenes Element hinzufügen", um dem Projekt vorhandene Codedateien hinzuzufügen.
//   6. Um dieses Projekt später erneut zu öffnen, wechseln Sie zu "Datei" > "Öffnen" > "Projekt", und wählen Sie die SLN-Datei aus.
