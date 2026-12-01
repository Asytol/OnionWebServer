#ifndef _OnionServer_H
#define _OnionServer_H
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define CRLF "\r\n"
#define HTML_Continue "HTTP/1.1 100 Continue"
#define HTTP_OK "HTTP/1.1 200 OK"
#define HTTP_Created "HTTP/1.1 201 Created"
#define HTTP_NoContent "HTTP/1.1 204 No Content"
#define HTTP_ResetContent "HTTP/1.1 205 Reset Content"

struct Client {
    int FileDescriptor;
    bool InUse;
};

int SendResponse(int ClientFd, char* msg, int ResponseLength);

struct Response {
    char* Content;
    size_t ResponseLength;
};

struct Response CraftHtmlOkResponse(char* Date, char* ContentType, char* Content, size_t ContentLen);

int SendHtmlNoResponse(int ClientFd);

int SendHtmlResetResponse(int ClientFd);

struct Page {
    char* Content;
    size_t ContentLength;
};

struct Body {
    int body_start;
    int body_end;
};

struct Body GetBodyPosition(char* PageName);

int WriteToPageBody(char* PageName, char* Content, size_t ContentLength);
//Reads a specific page from Pages section
struct Page ReadPage(char* PageName);

//The paramaters returned by a post function, having a list of strings and a Paramater amount
struct PostParamaters {
    size_t ParamaterAmount;
    char** Paramaters;
    char** Values;
};

//Registers a post function
int RegisterPost(int (*handler)(int, char*, struct PostParamaters), char* name);

size_t CrlfStrlen(char* string);

char* NormaliseHtmlPostValue(char* value,size_t length);

//The way Paramaters are extracted internally. This is exposed in the library incase you need it. (Requires in the whole client recv, not just the end)
struct PostParamaters ExtractPostParamaters(char* FullRequest);

//Should almost never be used as the onion client should already free paramaters automatically
int FreePostParamaters(struct PostParamaters Paramaters);

int StartServer();

#endif