#include "../tftp.h"

int validate_ip(char *ip)
{
    int dots = 0;

    for(int i = 0; ip[i] != '\0'; i++)
    {
        if(ip[i] == '.')
            dots++;
    }

    return dots == 3;
}

void connect_fun(struct sockaddr_in *server, int *connected)
{
    char ip[50];

    printf("Enter Server IP : ");

    scanf("%s", ip);

    if(validate_ip(ip))
    {
        server->sin_family = AF_INET;

        server->sin_port = htons(PORT);

        server->sin_addr.s_addr = inet_addr(ip);

        *connected = 1;

        printf("Connected Successfully\n");
    }
    else
    {
        printf("Invalid IP Address\n");
    }
}

void mode_fun(int *mode)
{
    int choice;

    printf("\n1.Normal Mode\n");
    printf("2.Octet Mode\n");
    printf("3.Netascii Mode\n");

    printf("Enter Choice : ");

    scanf("%d",&choice);

    if(choice == 1)
    {
        *mode = NORMAL_MODE;

        printf("Normal Mode Selected\n");
    }
    else if(choice == 2)
    {
        *mode = OCTET_MODE;

        printf("Octet Mode Selected\n");
    }
    else if(choice == 3)
    {
        *mode = NETASCII_MODE;

        printf("Netascii Mode Selected\n");
    }
}

int convert_to_netascii(char *src, int len, char *dest)
{
    int j = 0;

    for(int i = 0; i < len; i++)
    {
        if(src[i] == '\n')
        {
            dest[j++] = '\r';

            dest[j++] = '\n';
        }
        else
        {
            dest[j++] = src[i];
        }
    }

    return j;
}

int convert_from_netascii(char *src, int len, char *dest)
{
    int j = 0;

    for(int i = 0; i < len; i++)
    {
        if(src[i] == '\r' && src[i + 1] == '\n')
        {
            dest[j++] = '\n';

            i++;
        }
        else
        {
            dest[j++] = src[i];
        }
    }

    return j;
}

void put_fun(int sfd, struct sockaddr_in *server, int mode)
{
    char fname[100];

    int fd;

    int pack_no = 1;

    REQ_PACKET req;

    ACK_STATUS ack;

    DATA_PACKET dp;

    ACK_PACKET ap;

    printf("Enter File Name : ");

    scanf("%s", fname);

    fd = open(fname, O_RDONLY);

    if(fd < 0)
    {
        printf("File Not Present\n");

        return;
    }

    printf("File Present\n");

    req.op = PUT;

    req.mode = mode;

    strcpy(req.fname, fname);

    sendto(sfd, &req, sizeof(req), 0, (struct sockaddr *)server, sizeof(*server));

    printf("Filename Sent To Server\n");

    recvfrom(sfd, &ack, sizeof(ack), 0, NULL, NULL);

    if(ack.status != 1)
    {
        printf("ACK Failure\n");

        close(fd);

        return;
    }

    printf("ACK Received From Server\n");

    printf("Server Ready To Receive File\n");

    while(1)
    {
        if(mode == NORMAL_MODE)
        {
            dp.no_of_bytes = read(fd, dp.data, PACKET_SIZE);
        }
        else if(mode == OCTET_MODE)
        {
            dp.no_of_bytes = read(fd, dp.data, 1);
        }
        else
        {
            char temp[1024];

            int n = read(fd, dp.data, PACKET_SIZE);

            dp.no_of_bytes = convert_to_netascii(dp.data, n, temp);

            memcpy(dp.data, temp, dp.no_of_bytes);
        }

        dp.pack_no = pack_no;

        if(dp.no_of_bytes == 0)
        {
            sendto(sfd, &dp, sizeof(dp), 0, (struct sockaddr *)server, sizeof(*server));

            printf("EOF Sent\n");

            break;
        }

        while(1)
        {
            sendto(sfd, &dp, sizeof(dp), 0, (struct sockaddr *)server, sizeof(*server));

            printf("Packet %d Sent (%d bytes)\n", dp.pack_no, dp.no_of_bytes);

            recvfrom(sfd, &ap, sizeof(ap), 0, NULL, NULL);

            if(ap.pack_no == dp.pack_no && ap.no_of_bytes == dp.no_of_bytes)
            {
                printf("Valid ACK Received For Packet %d\n", ap.pack_no);

                break;
            }

            printf("Retransmitting Packet %d\n", dp.pack_no);
        }

        pack_no++;
    }

    close(fd);

    printf("PUT Successful\n");
}

void get_fun(int sfd, struct sockaddr_in *server, int mode)
{
    char fname[100];

    int fd;

    REQ_PACKET req;

    ACK_STATUS ack;

    DATA_PACKET dp;

    ACK_PACKET ap;

    printf("Enter File Name : ");

    scanf("%s", fname);

    req.op = GET;

    req.mode = mode;

    strcpy(req.fname, fname);

    sendto(sfd, &req, sizeof(req), 0, (struct sockaddr *)server, sizeof(*server));

    printf("GET Request Sent To Server\n");

    recvfrom(sfd, &ack, sizeof(ack), 0, NULL, NULL);

    if(ack.status != 1)
    {
        printf("File Not Present On Server\n");

        return;
    }

    printf("File Present On Server\n");

    fd = open(fname, O_CREAT | O_WRONLY | O_TRUNC, 0666);

    if(fd < 0)
    {
        perror("open");

        return;
    }

    while(1)
    {
        recvfrom(sfd, &dp, sizeof(dp), 0, NULL, NULL);

        if(dp.no_of_bytes == 0)
        {
            printf("EOF Received\n");

            break;
        }

        if(mode == NETASCII_MODE)
        {
            char temp[1024];

            int n = convert_from_netascii(dp.data, dp.no_of_bytes, temp);

            write(fd, temp, n);
        }
        else
        {
            write(fd, dp.data, dp.no_of_bytes);
        }

        printf("Packet %d Received (%d bytes)\n", dp.pack_no, dp.no_of_bytes);

        ap.pack_no = dp.pack_no;

        ap.no_of_bytes = dp.no_of_bytes;

        sendto(sfd, &ap, sizeof(ap), 0, (struct sockaddr *)server, sizeof(*server));

        printf("ACK Sent For Packet %d\n", ap.pack_no);
    }

    close(fd);

    printf("GET Successful\n");
}