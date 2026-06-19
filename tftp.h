#ifndef TFTP_H
#define TFTP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 3000

#define CONNECT 1
#define PUT 2
#define GET 3
#define MODE 4

#define NORMAL_MODE 0
#define OCTET_MODE 1
#define NETASCII_MODE 2

#define PACKET_SIZE 512

typedef struct
{
    int op;
    int mode;
    char fname[100];
}REQ_PACKET;

typedef struct
{
    int status;
}ACK_STATUS;

typedef struct
{
    char data[PACKET_SIZE];
    int no_of_bytes;
    int pack_no;
}DATA_PACKET;

typedef struct
{
    int no_of_bytes;
    int pack_no;
}ACK_PACKET;

/* Client Functions */

int validate_ip(char *ip);

void connect_fun(struct sockaddr_in *server, int *connected);

void mode_fun(int *mode);

void put_fun(int sfd, struct sockaddr_in *server, int mode);

void get_fun(int sfd, struct sockaddr_in *server, int mode);

/* Server Functions */

void put_server_fun(int sfd, int fd, struct sockaddr_in *client, socklen_t len, int mode);

void get_server_fun(int sfd, int fd, struct sockaddr_in *client, socklen_t len, int mode);

/* Netascii Functions */

int convert_to_netascii(char *src, int len, char *dest);

int convert_from_netascii(char *src, int len, char *dest);

#endif