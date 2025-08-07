#ifdef _WIN32
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma comment (lib, "Ws2_32.lib")
#include <WinSock2.h>
#include <WS2tcpip.h>
#endif

#ifdef __linux__
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <string.h>
#include <string>
#include <netinet/in.h>
#include <fcntl.h>
#endif

#include "message_receiver.h"
#include <cstring>
#include <vector>
#include <thread>
#include <iostream>

#include <signal.h>


MessageReceiver::MessageReceiver()// : ip {ip}, port {port}
{
	memset(this->message, 0, this->kMessageSize);
}

MessageReceiver::~MessageReceiver()
{
    //delete qsock;
}

int MessageReceiver::Connect(std::string ip, uint16_t port)
{
	if (!this->started.load())
	{
        this->connected = false;
        this->ip = ip;
        this->port = port;

		this->stopped.store(false);
		this->initialized.store(false);
		this->started.store(true);
		std::thread thrd(&MessageReceiver::ThreadHandler, this);
		thrd.detach();
		while (!this->initialized.load());
	}
	return 0;
}

int MessageReceiver::Disconnect()
{
	this->stopped.store(true);
	while (this->started.load());
	return 0;
}

int MessageReceiver::GetMessageID()
{
	this->mtx.lock();
    int32_t val = *reinterpret_cast<int32_t*>(this->message + this->kBytePos_MessageID);
	this->mtx.unlock();
    return val;
}

int MessageReceiver::GetDetectorValue(int line, int detector)
{
	this->mtx.lock();
	int addr = this->kBytePos_MatrixOffset + (line * 41 + detector) * 3;
	int32_t val = *reinterpret_cast<int32_t*>(this->message + addr);
    int one = 1;
    if ((val >> 23) & one)
	{
		val |= 0xFF000000;
	}
	else
	{
		val &= 0x00FFFFFF;
	}
	this->mtx.unlock();
	return val;
}

double MessageReceiver::GetFrequency()
{
    this->mtx.lock();
    double freq = this->frequency;
    this->mtx.unlock();
    return freq;
}

bool MessageReceiver::IsConnected()
{
    this->mtx.lock();
    bool conn = this->connected;
    this->mtx.unlock();
    return conn;
}

int MessageReceiver::CreateSocket()
{
    timeout.tv_sec = 0;
    timeout.tv_usec = 100 * 1000; // 100 ms
    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    //setsockopt(sock, SOL_SOCKET, SO_REUSEADDR , nullptr, sizeof(int));
   // setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO , &timeout, sizeof(int));
    return sock;
}

int MessageReceiver::ConnectToSocket(int fd, const struct sockaddr* addr, int len)
{
    /*timeout.tv_sec = 0;
    timeout.tv_usec = 100 * 1000; // 100 ms

    int conn;// = connect(fd, reinterpret_cast<const sockaddr*>(addr), static_cast<socklen_t>(len));

    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(fd, &fds);

    int retval = select(fd + 1, &fds, nullptr, nullptr, &timeout);
    if(retval == 1)
    {
        //conn = connect(fd, reinterpret_cast<const sockaddr*>(addr), static_cast<socklen_t>(len));
        if(FD_ISSET(fd, &fds))
        {
            std::cout << "FD_SET!\n";
            return 1;
        }
        else {
            return  0;
        }
    }

    return retval; */

    return connect(fd, reinterpret_cast<const sockaddr*>(addr), static_cast<socklen_t>(len));
}

void MessageReceiver::ThreadHandler()
{
#ifdef __linux__
	sockaddr_in hint;
	memset(&hint, 0, sizeof(hint));
	inet_pton(AF_INET, this->ip.c_str(), &hint.sin_addr);
	hint.sin_port = htons(this->port);
	hint.sin_family = AF_INET;

    int sock = this->CreateSocket();
    //std::cout << "sock 1 = " << sock << std::endl;
    //if (sock == -1) { return; }

	// create vector
	std::vector<char> message_vec;
	int bytes_received = 0;
	char buff[kBufferSize];
	memset(buff, 0, kBufferSize);

	this->initialized.store(true);

	auto start = std::chrono::system_clock::now(); // TIME MEASUREMENT
	while (!this->stopped.load())
	{
		auto end = std::chrono::system_clock::now(); // TIME MEASUREMENT
        ssize_t recv_size = recv(sock, buff, kBufferSize, 0);
        //std::cout << "recv_size = " << recv_size << std::endl;
        if (recv_size > 0)
		{
			bytes_received += recv_size;
			for (int i = 0; i < recv_size; ++i)
			{
				message_vec.push_back(buff[i]); // !!!
			}

			if (bytes_received == kMessageSize)
			{
				end = std::chrono::system_clock::now();
                std::chrono::duration<double> elapsed_seconds = end - start;
				//std::cout << "receiving period(ms) : " << elapsed_seconds.count() * 1000
				//	<< "\trecv: " << recv_size << std::endl;
				start = std::chrono::system_clock::now();

				this->mtx.lock();
                this->frequency = 1. / elapsed_seconds.count();
                uint64_t vec_size = message_vec.size();
                for (uint64_t i = 0; i < vec_size; ++i) // !!!
				{
					this->message[i] = message_vec.at(i); // !!!
				}
				this->mtx.unlock();

				/* Clean buffer and vector */
				memset(buff, 0, kBufferSize);
				message_vec.clear(); // !!!
				bytes_received = 0;
			}
		}
		else
		{
			memset(this->message, 0, kMessageSize);
			shutdown(sock, SHUT_RDWR);
			close(sock);


            sock = this->CreateSocket();
            //std::cout << "Conn?\n";
            int conn = ConnectToSocket(sock, reinterpret_cast<const sockaddr*>(&hint), sizeof(hint));
            //std::cout << "Conn!\n";
            //if (conn)
            //std::cout << "conn " << conn << "\t";
            //std::cout << "error " << strerror(errno) << std::endl;
            if (conn < 0)
            {
				// Conn error
                //std::cout << "conn error " << stderr << std::endl;
            }

            this->mtx.lock();
            this->connected = (conn == 0);
            this->mtx.unlock();

            std::this_thread::sleep_for(std::chrono::milliseconds(500));
		}
	}
	memset(this->message, 0, kMessageSize);
	shutdown(sock, SHUT_RDWR);
	close(sock);
	this->started.store(false);
#endif
}
