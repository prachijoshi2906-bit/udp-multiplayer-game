#include <iostream>     //io library
#include <arpa/inet.h>    //network functions
#include <unistd.h>     //sys functions like close,usleep
#include <chrono>


using namespace std;     //write cout instead of std::cout etc

int main()
{
    int sockfd;                  //socket file descriptor var

    sockaddr_in serverAddr;          //server network info is present here

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);    //create udp sock, afinet-ipv4, sockdgram-udp, 0-default

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);                         //host to network short uses well known port 8080
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");     //converts ip string to bin

    float x = 0;
    float y = 0;
    int sequence = 0;
    int last_sequence = -1;
    long previous_latency = 0;

    while(true)
    {
        x++;
        y++;
        
        auto now = std::chrono::high_resolution_clock::now();

long timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
    now.time_since_epoch()).count();

        string message = to_string(sequence) + "," + to_string(x) + "," + to_string(y) + "," + to_string(timestamp);    //conv coordinate nos to string

        sendto(sockfd, message.c_str(), message.length(), 0,      //send udp packet to server .cstr() is data to be sent, 0 flags set
               (sockaddr*)&serverAddr, sizeof(serverAddr));
        sequence++;

        cout << "Sent packet: " << message << endl;            //prints packet sent

        char buffer[1024];
        

        recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);      //recv udp packet from server, null ignores sender address
        
        auto now2 = std::chrono::high_resolution_clock::now();

long receive_time = std::chrono::duration_cast<std::chrono::milliseconds>(
    now2.time_since_epoch()).count();
    
    long latency = receive_time - timestamp;


 
        cout << "Server update: " << buffer << endl;                  //print server msg
        
        cout << "Latency: " << latency << " ms" << endl;
        long jitter = abs(latency - previous_latency);

cout << "Jitter: " << jitter << " ms" << endl;

previous_latency = latency;
        
        if(sequence != last_sequence + 1 && last_sequence != -1)
{
    cout << "Packet loss detected!" << endl;
}


last_sequence = sequence;

        usleep(50000);                                      // 20 updates/sec so 50000 microseconds taken to send packets one by one
    }

    close(sockfd);                          //close socket connection

    return 0;
}


/*
The client creates a UDP socket and continuously sends player position updates to the server. 
The server broadcasts the updated game state, which the client receives and displays. 
Packet transmission frequency is controlled using a timed delay to optimize update rate and network performance.

Since UDP does not implement flow control or congestion control, we regulate the packet transmission rate at the application level. 
A timer is used to control how frequently position updates are sent to the server, preventing excessive packet generation while maintaining smooth real-time updates.
*/
