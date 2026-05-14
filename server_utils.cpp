#include<bits/stdc++.h>
#include<ctime>
#include <cstring>      
#include <netdb.h>      
#include <arpa/inet.h> 
#include <string>     
#include<vector>
#include<map>
#include "server_utils.h"
using namespace std;

// Receives a chunk of data from the socket and appends it to a string.
int keep_recv(int sockfd,string &recv_str){
    char buf[MAXLEN];
    int byt_recv=recv(sockfd,&buf[0],MAXLEN-1,0);
    if(byt_recv<0) return 0;
    buf[byt_recv] = '\0';
    recv_str+=buf;
    if(buf[byt_recv-1]=='\0'){
        return 0;
    }
    return 1;
}

// Receives a complete message from the socket by calling keep_recv repeatedly.
string recv_msg(int sockfd){
    int status = 1;
    string recv_str="";
    char buf[MAXLEN+1];
    int rcv = recv(sockfd, buf, MAXLEN, 0);
    if (rcv < 0) return "";
    buf[rcv+1] = '\n';
    recv_str += buf;
    return recv_str;
}

// Sends a complete message to the socket, handling large messages that require multiple send calls.
int send_msg(int newsockfd,string& msg){
    const char* buffer = msg.c_str();
    int total = 0;
    int bytesleft = msg.size()+1;
    int len = msg.size()+1;
    int byte_sent;

    while(total<msg.size()+1){
        int byte_sent = send(newsockfd,buffer+total,bytesleft,0);
        if(byte_sent==-1) break;
        total+=byte_sent;
        bytesleft-=byte_sent;
    }
    if(len==total) return len;
    else return -1;
    
}

// Splits a string into tokens based on spaces.
void parse(string request, vector<string>& tokens){
    string s = "";
    int ptr = 0;
    while(ptr<request.size()){
        if(request[ptr]==' '){
            while(ptr<request.size() && request[ptr]==' ') ptr++;
            tokens.push_back(s);
            s = "";
            continue;
        }
        s+=request[ptr];
        ptr++;
    }
    if(s!=" ") tokens.push_back(s);
}

// Splits a string into lines based on newline characters ('\n').
void parse_on_lines(string request,vector<string>& lines){
    string s = "";
    int ptr = 0;
    while(ptr<request.size()){
        if(request[ptr]=='\n'){
            ptr++;
            if(ptr<request.size() && request[ptr]=='\n'){
                lines.push_back("\n");
                ptr++;
            }
            lines.push_back(s);
            s = "";
            continue;
        }
        s+=request[ptr];
        ptr++;
    }
    if(s!="\n") lines.push_back(s);
}

// Extracts HTTP headers from request lines and stores them in a map.
void get_headers(vector<string>& lines, unordered_map<string,string> &headers){
    for(int i=1;i<lines.size();i++){
        string line = lines[i];
        int ptr = 0;
        while(ptr<line.size() && line[ptr]!=':') ptr++;
        if(ptr==line.size()) break;
        string key = line.substr(0,ptr);
        string value = line.substr(ptr+1);
        headers[key] = value;
    }
}

// Generates an HTTP date string for the "Expires" header.
string get_expiry_date() {
    time_t now = time(0) +  (3 * 24 * 60 * 60);
    struct tm *gmt = gmtime(&now); 
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S GMT", gmt);
    return string(buffer);
}

// Retrieves content from a file and sets the status accordingly (200 OK or 404 Not Found).
void get_content(string &filename,string &content, string&status){
    ifstream file(filename, ios::binary);
    if(!file) {
        content = "";
        status = "404 Not Found";
        return;
    }
    ostringstream buffer;
    buffer << file.rdbuf();
    status = "200 OK";
    content = buffer.str();
    if(content.size()==0) status = "404 Not Found";
}

// Writes content from a PUT request body into a new file.
void update_content(vector<string>& lines, string &filename){
    int ptr;
    for(ptr=0;ptr<lines.size();ptr++){
        if(lines[ptr]=="\n") break;
    }
    ptr++;
    string content = lines[ptr+1];

    ofstream out_file(filename,ios::binary);
    if(!out_file){
        cerr<<"Error: Unable to create file"<<endl;
        return;
    }
    out_file<<content;
    out_file.close();
}

// Assembles the complete HTTP response string with headers and content.
string generate_response(string&content, string&status, const string& contentType){
    string response = "HTTP/1.1 "+status+"\r\n";
    response+= "Expires: "+get_expiry_date()+"\r\n";
    response+= "Cache-Control: no-store\r\n";
    response+= "Content-language: en-us\r\n";
    response+= "Content-Length: "+to_string(content.size())+"\r\n";
    response+= "Content-Type: "+contentType+"\r\n";
    response+= "\n";
    response+= content;
    return response;
}