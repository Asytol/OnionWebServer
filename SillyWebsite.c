#include "OnionServer.h"
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int RegisterWholesomeMessage(int ClientFd, char* name, struct PostParamaters Paramaters){

    for(int i = 0; i < Paramaters.ParamaterAmount; i++){
        printf("Value: %d = (%s)\n",i + 1,*(Paramaters.Values + i));
    }

    WriteToPageBody("Pages/WholesomeMessages.html",*Paramaters.Values , strlen(*Paramaters.Values));

    int Status = SendHtmlResetResponse(ClientFd);

    return 0;
};

int main(int argc, char** argv){

    RegisterPost(RegisterWholesomeMessage, "/action_page.php");
    
    return StartServer();
}