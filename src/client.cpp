#include <sys/socket.h>
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(){

    const char* SERVER_IP = "127.0.0.1";
    const int PORT = 8080;

    // UI-styling
    const char* BANNER = R"(
   ,ggggggg,                                                                     
 ,dP""""""Y8b   I8      I8               ,dPYb,               8I                 
 d8'    a  Y8   I8      I8               IP'`Yb               8I                 
 88     "Y8P'8888888888888888            I8  8I  gg           8I   gg            
 `8baaaa        I8      I8               I8  8'  ""           8I   ""            
,d8P""""        I8      I8     ,gggg,gg  I8 dP   gg     ,gggg,8I   gg     ,g,    
d8"             I8      I8    dP"  "Y8I  I8dP    88    dP"  "Y8I   88    ,8'8,   
Y8,            ,I8,    ,I8,  i8'    ,8I  I8P     88   i8'    ,8I   88   ,8'  Yb  
`Yba,,_____,  ,d88b,  ,d88b,,d8,   ,d8b,,d8b,_ _,88,_,d8,   ,d8b,_,88,_,8'_   8) 
  `"Y8888888  8P""Y8  8P""Y8P"Y8888P"`Y88P'"Y888P""Y8P"Y8888P"`Y88P""Y8P' "YY8P8P 
                                                                                    v1.0 - Oussama ETTAOUIL
    )";


    // 1. Create a TCP socket
    // AF_INET → IPv4 addresses (e.g. 192.168.1.1)
	// AF_INET6 → IPv6 addresses (e.g. 2001:db8::1)
		
	// SOCK_STREAM (tcp) : Socket Type
	// SOCK_DGRAM → UDP
	// SOCK_RAW → raw sockets — direct access to lower-level protocols (e.g. crafting your own IP/ICMP packets), typically requires elevated privileges.
    
    int sock = socket(AF_INET, SOCK_STREAM, 0); 
    if (sock < 0) {
        std::cerr << "Failed to create socket\n";
        return 1;
    }


    // 2. Specify server address
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);


    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address\n";
        close(sock);
        return 1;
    }

    //3- connect to the server
    if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) < 0){
        std::cerr <<"Connection failed \n";
        close(sock);
        return 1;
    }

    //4- send a request to the server

    std::cout << BANNER << std::endl;
    std::cout << "Ettaledis KV DB - Client Side: \n Enter your command:"<< std::endl;

    std::string request = ""; //fill later
    while(1){

        std::getline(std::cin,request);
        if (request == "exit"){
            break;
        };
        request= request + "\n";
        send(sock,request.c_str(), request.size(),0);

        //5- Receive the server s response
        char buffer[1024] = {0};
        ssize_t bytes_received = recv(sock, buffer,sizeof(buffer)-1, 0);
        std::cout << "Server response: "<< buffer << std::endl;
    }

    //6-close the connection
    close(sock);
    return 0;
}
