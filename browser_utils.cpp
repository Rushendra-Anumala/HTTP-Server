#include<bits/stdc++.h>
#include<ctime>
#include <cstring>      
#include <netdb.h>      
#include <arpa/inet.h> 
#include <string>     
#include "browser_utils.h"
#define MAXLEN 50
using namespace std;

int keep_recv(int sockfd,string &recv_str){
    char buf[MAXLEN];
    int byt_recv=recv(sockfd,&buf[0],MAXLEN-1,0);
    buf[byt_recv] = '\0';
    if(byt_recv<0) return 0;
    recv_str+=buf;
    if(buf[byt_recv-1]=='\0'){
        return 0;
    }
    return 1;
}

string recv_msg(int sockfd){
    int status = 1;
    string recv_str="";
    while(status!=0){
        status = keep_recv(sockfd,recv_str);
    }
    return recv_str;
}

void parse(string command, vector<string>& tokens){
    string s = "";
    int ptr = 0;
    while(ptr<command.size()){
        if(command[ptr]==' '){
            while(ptr<command.size() && command[ptr]==' ') ptr++;
            tokens.push_back(s);
            s = "";
            continue;
        }
        s+=command[ptr];
        ptr++;
    }
    if(s!=" ") tokens.push_back(s);
}

string getDomain(string url){
    string domain = "";
    url = url.substr(7);
    for(int i=0;i<url.size();i++){
        if(url[i]=='/') break;
        domain+=url[i];
    }
    return domain;
}

string getIp(string url){
    string hostname = getDomain(url);
    if(hostname=="127.0.0.1") return hostname;
    struct hostent *host = gethostbyname(hostname.c_str());
    if(!host){
        cerr<<"Error : Not able to resolve the hostname"<<endl;
        return "No Ip found";
    }
    cout<<"Hostname "<<hostname<<endl;
    cout<<"Official Name "<<host->h_name<<endl;

    cout<<"IP Address:"<<endl;
    string ip="";
    for(int i=0;host->h_addr_list[i]!=NULL;i++){
        struct in_addr addr;
        memcpy(&addr,host->h_addr_list[i],sizeof(struct in_addr));
        ip =inet_ntoa(addr);
    }
    return ip;
}

int getPORT(string url){
    int PORT = 8000;
    return PORT; //To be updated later
}

string getfiletype(string s){
    string filetype = "";
    for(int i=s.length()-1;i>=0;i--){
        if(s[i]=='.') break;
        filetype = s[i]+filetype;
    }
    return filetype;
}

string get_if_modified_since() {
    time_t now = time(0) - (2 * 24 * 60 * 60); 
    struct tm *gmt = gmtime(&now);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S GMT", gmt);
    return "If-Modified-Since: " + string(buffer) + "\r\n";
}

string get_http_date() {
    time_t now = time(0);
    struct tm *gmt = gmtime(&now); 
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S GMT", gmt);
    return string(buffer);
}

string trim(string url){
    string trimmed = "";
    url = url.substr(7);
    for(int i=0;i<url.size();i++){
        if(url[i]=='/'){
            trimmed = url.substr(i);
            break;
        }
    }
    return trimmed;
}

void send_get_request(int sockfd,string url){
    string domain = getDomain(url);
    url = trim(url);
    string host = "HOST:"+domain+"\r\n";
    string connection = "Connection: close\r\n";
    string date = "Date: "+get_http_date()+"\r\n";
    string accept = "Accept: "+ getfiletype(url)+"\r\n";
    string acceptlang = "Accept-Language: en-us,en;q=0.8\r\n";
    string if_modified_since = "If-Modified-Since: "+get_if_modified_since()+"\r\n";
    string contentlan = "Content-language: en-us\r\n";
    string request = "GET "+url+" HTTP/1.1\r\n"+host+connection+date+accept+acceptlang+contentlan+"\r\n";
    send(sockfd,request.c_str(),request.size()+1,0);
}

void send_put_request(int sockfd,string url, string filename){
    string domain = getDomain(url);
    url = trim(url);
    string host = "HOST:"+domain+"\r\n";
    string connection = "Connection: close\r\n";
    string date = "Date: "+get_http_date()+"\r\n";
    string contentlan = "Content-language: en-us\r\n";
    string contentlength = "Content-Length: 1024\r\n"; //Update logic here
    string contentType = "Content-Type: "+getfiletype(filename)+"\r\n";
    string request = "PUT "+url+" HTTP/1.1\r\n"+host+connection+date+contentlan+contentlength+contentType+"\r\n";
    cout<<"Sent Request: "<<request<<endl;
    send(sockfd,request.c_str(),request.size()+1,0);
}

void open(const string& content, const string& extension){
    string filename = "temp."+extension;
    ofstream out_file(filename,ios::binary);
    if(!out_file){
        cerr<<"Error: Unable to create file"<<endl;
        return;
    }
    out_file<<content;
    out_file.close();
    string command = "xdg-open ";
    if(extension=="html") command = "google-chrome ";
    command+=filename+" &";
    system(command.c_str());
}

void process_response(string& response){
    string content = "";
    int ptr;
    for(ptr=0;ptr<response.size();ptr++){
        if(ptr+1<response.size() && response[ptr]=='\n' && response[ptr+1]=='\n') break;
    }
    ptr+=2;
    if(ptr<response.size()){
        content = response.substr(ptr);
    }
    open(content,"html");
}
