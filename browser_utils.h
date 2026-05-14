#ifndef BROWSER_UTILS_H
#define BROWSER_UTILS_H

#include <string>
#include <vector>

using namespace std;

string getIp(string url);
int getPORT(string url);
string getfiletype(string s);
string get_if_modified_since();
string get_http_date();
void send_get_request(int sockfd, string url);
void send_put_request(int sockfd, string url, string filename);
int keep_recv(int sockfd, string &recv_str);
string recv_msg(int sockfd);
void parse(string command, vector<string>& tokens);
string getDomain(string url);
void process_response(string& response);

#endif // BROWSER_UTILS_H