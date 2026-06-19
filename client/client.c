#include "../tftp.h"

int main()
{
    int sfd;
    int choice;
    int connected = 0;
    int mode = NORMAL_MODE;

    struct sockaddr_in server;

    sfd = socket(AF_INET, SOCK_DGRAM, 0);

    if(sfd < 0)
    {
        perror("socket");
        exit(1);
    }

    while(1)
    {   printf("Menu: \n");
        printf("\n1.Connect\n");
        printf("2.Put\n");
        printf("3.Get\n");
        printf("4.Mode\n");
        printf("5.Exit\n");

           printf("\nEnter Choice : ");

        if(scanf("%d",&choice) != 1)
        {
            printf("Invalid Input\n");

            while(getchar() != '\n');

            continue;
        }

        switch(choice)
        {
            case 1:

                connect_fun(&server, &connected);

                break;

            case 2:

                if(connected == 0)
                {
                    printf("Connect First\n");

                    break;
                }

                put_fun(sfd, &server, mode);

                break;

            case 3:

                if(connected == 0)
                {
                    printf("Connect First\n");

                    break;
                }

                get_fun(sfd, &server, mode);

                break;

            case 4:
                 if(connected == 0)
                {
                    printf("Connect First\n");

                    break;
                }
                mode_fun(&mode);

                break;

            case 5:

                close(sfd);

                exit(0);

            default:

                printf("Invalid Choice\n");
        }
    }

    return 0;
}