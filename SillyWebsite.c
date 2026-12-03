#include "OnionServer.h"
#include "StringFunctions.h"

#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int RegisterWholesomeMessage(int ClientFd, char* name, struct PostParamaters Paramaters){
    
    size_t length = *(Paramaters.Lengths);
    ReplaceCharacter(*(Paramaters.Values), *(Paramaters.Lengths), '+', ' ');

    char* Content = malloc(3 + length + 4 + 1);

    memcpy(Content,"<p>",3);
    memcpy((Content + 3), *(Paramaters.Values),length);
    memcpy((Content + 3 + length),"</p>",5);

    WriteToPageBody("Pages/WholesomeMessages.html",Content , 3 + length + 4);

    int Status = SendHtmlResetResponse(ClientFd);

    free(Content);
    return 0;
};

char stringtest[] = "hello#e# neighbor";

int main(int argc, char** argv){

    RegisterPost(RegisterWholesomeMessage, "/action_page.php");
    
    return StartServer();
}