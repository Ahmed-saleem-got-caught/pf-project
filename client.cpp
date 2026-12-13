#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <arpa/inet.h>
#include <openssl/evp.h>
#include <unistd.h>  // Include this for close()
#include <ctime>     // For time formatting

using namespace std;

// Function to calculate SHA-256 hash of a string
string calculateSHA256(const string& data) {
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int length = 0;

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, data.c_str(), data.size());
    EVP_DigestFinal_ex(ctx, hash, &length);
    EVP_MD_CTX_free(ctx);

    // Convert the hash to a hexadecimal string
    ostringstream oss;
    for (unsigned int i = 0; i < length; ++i) {
        oss << hex << setw(2) << setfill('0') << (int)hash[i];
    }
    return oss.str();
}

// Function to read file contents
string readFile(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        throw runtime_error("[ERROR 404] Failed to open file.");
    }

    ostringstream content;
    content << file.rdbuf();
    return content.str();
}

// Function to get current timestamp
string getCurrentTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char time_str[20];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", ltm);
    return string(time_str);
}

int main() {
    const char* SERVER_IP = "127.0.0.1";
    const int SERVER_PORT = 8080;

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        cerr << "[ERROR 404] Socket creation failed." << endl;
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        cerr << "[ERROR 404] Connection to server failed." << endl;
        cout << "Make sure the server program is running!" << endl;
        return 1;
    }

    string filePath;
    cout << "===========================\n";
    cout << "        Client Program\n";
    cout << "===========================\n";
    cout << "Ahmed Saleem (2603540)\n Minahil Ishfaq (2603534)\n Sardar Maaz (2603639)";
    cout << "===========================\n";
    cout << "Timestamp: " << getCurrentTime() << endl;
    cout << "===========================\n";

    cout << "Enter file path: ";
    cin >> filePath;

    try {
        string fileContents = readFile(filePath);
        cout << "\nFile Contents:\n";
        cout << "===========================\n";
        cout << fileContents << endl;

        string computedHash = calculateSHA256(fileContents);
        cout << "===========================\n";
        cout << "Generated Hash: " << computedHash << endl;

        // Sending data: file contents + delimiter + hash
        string dataToSend = fileContents + "\n---HASH---\n" + computedHash;
        send(clientSocket, dataToSend.c_str(), dataToSend.length(), 0);
        cout << "\nFile and hash sent to server ! \n";
        cout << "===========================\n";
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    close(clientSocket);  // Close the socket
    return 0;
}

