#ifndef SERVER_UTILS_H
#define SERVER_UTILS_H

#include <bits/stdc++.h>
#include <ctime>
#include <cstring>
#include <netdb.h>
#include <arpa/inet.h>
#include <string>

#define MAXLEN 2048

using namespace std;

int keep_recv(int sockfd, string &recv_str);
string recv_msg(int sockfd);
void parse(string request, vector<string>& tokens);
void parse_on_lines(string request, vector<string>& lines);
void get_headers(vector<string>& lines, unordered_map<string, string>& headers);
string get_expiry_date();
void get_content(string &filename, string &content, string &status);
void update_content(vector<string>& lines, string &filename);
string generate_response(string &content, string &status,const string &contentType);
int send_msg(int newsockfd, string& msg);

#endif // SERVER_UTILS_H