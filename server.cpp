#include <iostream>
#include <sstream>   // ostringstream ke liye zaroori hai
#include <iomanip>
#include <cstring>
#include <ctime>
#include <openssl/evp.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define CLOSE_SOCKET closesocket
    typedef int socklen_t;
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #define CLOSE_SOCKET close
    #define SOCKET int
    #define INVALID_SOCKET -1
#endif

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

    ostringstream oss;
    for (unsigned int i = 0; i < length; ++i) {
        oss << hex << setw(2) << setfill('0') << (int)hash[i];
    }
    return oss.str();
}

// Function to trim leading and trailing whitespace
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \n\r\t");
    size_t last = str.find_last_not_of(" \n\r\t");
    return (first == string::npos || last == string::npos) ? "" : str.substr(first, (last - first + 1));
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
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "[ERROR] WSAStartup failed." << endl;
        return 1;
    }
#endif

    const int PORT = 8080;

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "[ERROR 404] Socket creation failed." << endl;
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        cerr << "[ERROR 404] Bind failed." << endl;
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    if (listen(serverSocket, 1) < 0) {
        cerr << "[ERROR 404] Listen failed." << endl;
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    cout << "======================================================\n";
    cout << "                    Server Program\n";
    cout << "======================================================\n";
    cout << "  Ahmed Saleem (2603540)\n  Minahil Ishfaq (2603534)\n  Sardar Maaz (2603639)\n";
    cout << "======================================================\n";
    cout << "    Timestamp: " << getCurrentTime() << endl;
    cout << "======================================================\n";
    cout << "    Server is listening on port " << PORT << "...\n";
    cout << "======================================================\n";

    sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientLen);
    if (clientSocket == INVALID_SOCKET) {
        cerr << "[ERROR 404] Accept failed." << endl;
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    char buffer[10000] = {0};
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesRead <= 0) {
        cerr << "[ERROR 404] Failed to read data from client." << endl;
        CLOSE_SOCKET(clientSocket);
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    string receivedData(buffer, bytesRead);

    cout << "Received Data:\n";
    cout << "======================================================\n";
    cout << receivedData << endl;

    size_t delimiterPos = receivedData.find("\n---HASH---\n");
    if (delimiterPos == string::npos) {
        cerr << "[ERROR 404] Hash delimiter not found!" << endl;
        CLOSE_SOCKET(clientSocket);
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    string fileContents = receivedData.substr(0, delimiterPos);
    string receivedHash = receivedData.substr(delimiterPos + 11);

    string computedHash = calculateSHA256(fileContents);

    cout << "======================================================\n\n";
    cout << "Received Hash:  " << receivedHash << endl;
    cout << "Generated Hash: " << computedHash << "\n\n";

    if (trim(computedHash) == trim(receivedHash)) {
        cout << "======================================================\n";
        cout << "Correct! Nothing was changed, so the hashes match.\n";
        cout << "======================================================\n";
    } else {
        cout << "======================================================\n";
        cout << "Wrong! The hacker changed, so the hashes do not match.\n";
        cout << "======================================================\n";
    }

    CLOSE_SOCKET(clientSocket);
    CLOSE_SOCKET(serverSocket);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
