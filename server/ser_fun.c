#include "../tftp.h"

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
void put_server_fun(int sfd, int fd, struct sockaddr_in *client, socklen_t len, int mode)
{
    DATA_PACKET dp;

    ACK_PACKET ap;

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

        sendto(sfd, &ap, sizeof(ap), 0, (struct sockaddr *)client, len);

        printf("ACK Sent For Packet %d\n", ap.pack_no);
    }

    close(fd);

    printf("PUT Transfer Complete\n");
}

void get_server_fun(int sfd, int fd, struct sockaddr_in *client, socklen_t len, int mode)
{
    DATA_PACKET dp;

    ACK_PACKET ap;

    int pack_no = 1;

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
            sendto(sfd, &dp, sizeof(dp), 0, (struct sockaddr *)client, len);

            printf("EOF Sent\n");

            break;
        }

        while(1)
        {
            sendto(sfd, &dp, sizeof(dp), 0, (struct sockaddr *)client, len);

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

    printf("GET Transfer Complete\n");
}