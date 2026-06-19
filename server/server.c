#include "../tftp.h"

int main()
{
    int sfd;

    int fd;

    REQ_PACKET req;

    ACK_STATUS ack;

    struct sockaddr_in server;

    struct sockaddr_in client;

    socklen_t len = sizeof(client);

    sfd = socket(AF_INET, SOCK_DGRAM, 0);

    if(sfd < 0)
    {
        perror("socket");

        exit(1);
    }

    server.sin_family = AF_INET;

    server.sin_port = htons(PORT);

    server.sin_addr.s_addr = INADDR_ANY;

    if(bind(sfd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("bind");

        exit(1);
    }

    printf("Server Running...\n");

    while(1)
    {
        recvfrom(sfd, &req, sizeof(req), 0, (struct sockaddr *)&client, &len);

        if(req.op == PUT)
        {
            printf("\nPUT Request Received\n");

            printf("Mode : %d\n", req.mode);

            printf("File Name : %s\n", req.fname);

            fd = open(req.fname, O_CREAT | O_WRONLY | O_TRUNC, 0666);

            if(fd < 0)
            {
                ack.status = 0;

                sendto(sfd, &ack, sizeof(ack), 0, (struct sockaddr *)&client, len);

                continue;
            }

            printf("File Ready For Writing\n");

            ack.status = 1;

            sendto(sfd, &ack, sizeof(ack), 0, (struct sockaddr *)&client, len);

            printf("ACK Sent To Client\n");

            put_server_fun(sfd, fd, &client, len, req.mode);
        }
        else if(req.op == GET)
        {
            printf("\nGET Request Received\n");

            printf("Mode : %d\n", req.mode);

            printf("File Name : %s\n", req.fname);

            fd = open(req.fname, O_RDONLY);

            if(fd < 0)
            {
                ack.status = 0;

                sendto(sfd, &ack, sizeof(ack), 0, (struct sockaddr *)&client, len);

                printf("File Not Present\n");
            }
            else
            {
                ack.status = 1;

                sendto(sfd, &ack, sizeof(ack), 0, (struct sockaddr *)&client, len);

                printf("ACK Sent To Client\n");

                get_server_fun(sfd, fd, &client, len, req.mode);
            }
        }
    }

    close(sfd);

    return 0;
}