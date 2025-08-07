#ifndef MESSAGE_RECEIVER_H
#define MESSAGE_RECEIVER_H

#include <string>
#include <thread>
#include <atomic>
#include <mutex>

class MessageReceiver
{
	/* Message var */
	static const int kMessageSize = 5120;
    static const int kBufferSize = 1;
	char message[kMessageSize];

	static const int kBytePos_MessageID = 0;
	static const int kBytePos_MatrixOffset = 64;

	/* Server var */
	std::string ip;
    uint16_t port;
    struct timeval timeout;
    bool connected = 0;

	/* Thread var */
	std::mutex mtx;
	std::atomic<bool> started{ false };
	std::atomic<bool> initialized{ false };
	std::atomic<bool> stopped{ false };

    double frequency = 0;
public:
    MessageReceiver();
    ~MessageReceiver();
    int Connect(std::string ip, uint16_t port);
	int Disconnect();

	int GetMessageID();
	int GetDetectorValue(int line, int detector);
    double GetFrequency();
    bool IsConnected();
private:
    int CreateSocket();
    int ConnectToSocket(int fd, const struct sockaddr* addr, int len);
private:
	void ThreadHandler();
};



#endif
