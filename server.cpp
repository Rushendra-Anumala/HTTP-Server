#include<iostream>
#include<vector>
#include<cstdlib>
#include<cstring>
#include<unistd.h>
#include<limits.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<signal.h>
#include<netdb.h>
#include<map>
#include <thread>
#include "server_utils.h"
#include "browser_utils.h"
using namespace::std;

#define PORT 8000
#define backlog 5

void run(int newsockfd) {
    // cout << "new connections\n";
    string request,response;
    vector<string> lines;
    vector<string> tokens;
    unordered_map<string,string> headers;

    // 5. Receive and parse the client's request
    request = recv_msg(newsockfd);
    // cout<<"Request:"<<endl;
    // cout<<request<<endl;
    parse_on_lines(request,lines);
    // // cout<<lines[0]<<endl;
    parse(lines[0],tokens);
    get_headers(lines,headers);
    tokens[1] = tokens[1].substr(1);
    // // cout<<tokens[1]<<endl;

    // 6. Process the request (GET or PUT)
    if(tokens[0]=="GET"){
        string content,status;
        get_content(tokens[1],content,status);
        response = generate_response(content,status,"text/html");
    }else if(tokens[0]=="PUT"){
        update_content(lines,tokens[1]);
        string content = "";
        string status = "200 OK";
        response = generate_response(content,status,headers["Content-Type"]);
    }
    else{
        response = "HTTP/1.1 400 Bad Request\r\n";
    }

    // 7. Send the response back to the client
    int status = send_msg(newsockfd,response);
    
    // cout<<"Content sent:\n"<<response<<endl;
    
    
    // 8. Close the connection
    close(newsockfd);
}

int main(){
    int sockfd,newsockfd;
    socklen_t clilen;
    struct sockaddr_in cli_addr, serv_addr;

    // 1. Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM,0);
    if(sockfd<0){
        perror("Cannot create a socket at the server");
        exit(EXIT_FAILURE);
    }
    
    // 2. Bind the socket to an IP and Port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    int yes = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &yes, (sizeof(int))) == -1){
        perror("setsockopt");
        exit(1);
    }

    if(bind(sockfd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0){
        perror("Unable to bind");
        exit(EXIT_FAILURE);
    }

    // 3. Listen for incoming connections
    listen(sockfd,100000);
    // cout<<"Server listening on PORT : "<<PORT<<endl;

    while(true){
        // 4. Accept a new connection
        clilen  = sizeof(cli_addr);
        newsockfd = accept(sockfd,(struct sockaddr*)&cli_addr,&clilen);
        if(newsockfd<0){
            perror("Accept error");
            exit(EXIT_FAILURE);
        }

        std::thread t(run, newsockfd);
        t.detach();
    }
    return 0;
}