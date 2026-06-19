TFTP (Trivial File Transfer Protocol)

Description:
This project implements a simplified TFTP protocol using UDP socket programming in C. It enables file transfer between a client and a server using GET and PUT operations. Reliability is achieved through packet numbering, acknowledgements, and retransmission mechanisms.

Features:
• Client-Server architecture using UDP
• GET operation to download files
• PUT operation to upload files
• Packet-based file transfer
• ACK-based reliability
• Retransmission on packet loss
• Supports Normal, Octet, and Netascii modes
• File validation before transfer

Transfer Modes:
• Normal Mode – Transfers 512 bytes per packet
• Octet Mode – Transfers binary data without modification
• Netascii Mode – Transfers text files by converting newline characters to standard network format (\r\n)

System Calls Used:
• socket()
• bind()
• sendto()
• recvfrom()
• open()
• read()
• write()
• close()

Applications:
• File sharing over a network
• Understanding UDP communication
• Learning client-server architecture
• Studying TFTP protocol implementation

Outcome:
Successfully implemented a reliable file transfer system over UDP by using acknowledgements, packet sequencing, and retransmission techniques.
