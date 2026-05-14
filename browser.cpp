#include <iostream>
#include<vector>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "browser_utils.h"
using namespace::std;


int main() {
    int sockfd;
    struct sockaddr_in serv_addr;

    while(true){
        string command;
        cout<<"MyOwnBrowser>";
        getline(cin,command);
        cout<<command<<endl;
        vector<string> tokens;
        parse(command,tokens);
        if(tokens[0]=="QUIT") break;
        string method = tokens[0];
        string url = tokens[1];
        string ip = getIp(url);
        int PORT = getPORT(url);
        cout<<method<<" "<<url<<" "<<ip<<" "<<PORT<<endl;

        
        sockfd = socket(AF_INET, SOCK_STREAM, 0); //Creating the socket
        if (sockfd < 0) {
            perror("Unable to create a socket at the client");
            exit(EXIT_FAILURE);
        }
        

        serv_addr.sin_family = AF_INET; //Connecting to the server
        inet_aton(ip.c_str(), &serv_addr.sin_addr); // "127.0.0.1" Server is on the same machine
        serv_addr.sin_port = htons(PORT);
        if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
            perror("Unable to connect the client to the server");
            exit(EXIT_FAILURE);
        }
        cout<<"Connection Extablished with the Web Server with ip: "<<ip<<endl;

        if(method=="GET"){
            send_get_request(sockfd,url);
        }else if(method=="PUT"){
            string filename = tokens[2];
            send_put_request(sockfd,url,filename);
        }else{
            cout<<"Invalid Request"<<endl;
        }
        string response = recv_msg(sockfd);
        cout<<"Content length:"<<response.size()<<endl;
        cout<<"Response from the server:"<<endl;
        cout<<response<<endl;
        process_response(response);
        cout<<"Closing the connection on the client side"<<endl; 
        close(sockfd);
    }
    return 0;
}