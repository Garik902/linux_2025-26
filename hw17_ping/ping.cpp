#include "ping.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <netinet/ip.h>

unsigned short calculate_checksum(void *b, int len) {
    unsigned short *buf = (unsigned short *)b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(unsigned char *)buf;

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

bool send_ping(const std::string& ip_address) {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        std::cerr << "Error: Cannot create raw socket. Note: Raw sockets require root/sudo privileges.\n";
        return false;
    }

    struct timeval tv;
    tv.tv_sec = 2;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;

    if (inet_pton(AF_INET, ip_address.c_str(), &dest_addr.sin_addr) <= 0) {
        std::cerr << "Error: Invalid IPv4 address format.\n";
        close(sockfd);
        return false;
    }

    struct icmphdr icmp_req;
    memset(&icmp_req, 0, sizeof(icmp_req));
    icmp_req.type = ICMP_ECHO;
    icmp_req.code = 0;
    icmp_req.un.echo.id = htons(getpid() & 0xFFFF);
    icmp_req.un.echo.sequence = htons(1);
    icmp_req.checksum = calculate_checksum(&icmp_req, sizeof(icmp_req));

    if (sendto(sockfd, &icmp_req, sizeof(icmp_req), 0, (struct sockaddr*)&dest_addr, sizeof(dest_addr)) <= 0) {
        std::cerr << "Error: Failed to send ICMP packet.\n";
        close(sockfd);
        return false;
    }

    std::cout << "PING " << ip_address << " - waiting for reply...\n";

    char recv_buf[1024];
    struct sockaddr_in recv_addr;
    socklen_t addr_len = sizeof(recv_addr);

    int bytes_received = recvfrom(sockfd, recv_buf, sizeof(recv_buf), 0, (struct sockaddr*)&recv_addr, &addr_len);
    if (bytes_received <= 0) {
        std::cerr << "Request timed out.\n";
        close(sockfd);
        return false;
    }

    struct iphdr *ip_reply = (struct iphdr *)recv_buf;
    int ip_header_len = ip_reply->ihl * 4;
    struct icmphdr *icmp_reply = (struct icmphdr *)(recv_buf + ip_header_len);

    if (icmp_reply->type == ICMP_ECHOREPLY) {
        std::cout << bytes_received - ip_header_len << " bytes from "
                  << inet_ntoa(recv_addr.sin_addr) << ": icmp_seq="
                  << ntohs(icmp_reply->un.echo.sequence) << " ttl=" << (int)ip_reply->ttl << "\n";
        close(sockfd);
        return true;
    }

    std::cerr << "Received an ICMP packet, but it was not an Echo Reply.\n";
    close(sockfd);
    return false;
}