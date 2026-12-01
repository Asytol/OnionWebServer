#include "OnionServer.h"
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int RegisterWholesomeMessage(int ClientFd, char* name, struct PostParamaters Paramaters){
    char* Value = NormaliseHtmlPostValue(*Paramaters.Values,CrlfStrlen(*(Paramaters.Values)));

    size_t length = CrlfStrlen(Value);
    char* Content = malloc(3 + length + 4 + 1);

    memcpy(Content,"<p>",3);
    memcpy((Content + 3), Value,length);
    memcpy((Content + 3 + length),"</p>",5);

    WriteToPageBody("Pages/WholesomeMessages.html",Content , 3 + length + 4);

    int Status = SendHtmlResetResponse(ClientFd);

    free(Value);
    return 0;
};

int main(int argc, char** argv){

    RegisterPost(RegisterWholesomeMessage, "/action_page.php");
    
    return StartServer();
}