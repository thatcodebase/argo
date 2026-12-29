#pragma once

#include "iapi.h"

#if defined(_WIN32)
#include <WinSock2.h> //  WSADATA, SOCKET, BOOL, DWORD
#include <ws2ipdef.h> //  sockaddr_in6
#include <WS2tcpip.h> //  inet_pton
#else
#if defined(__linux__) || defined(__APPLE__)
#include <fcntl.h> //  O_RDWR, open
#include <netdb.h> //  gethostbyname
#include <netinet/in.h> //  socket, AF_, SOCK_, IPPROTO_
#include <signal.h> //  sigaction
#endif
#include <arpa/inet.h> //  inet_pton
#include <cerrno> //  errno
#include <cstdarg> //  va_list, va_start, vsnprintf
#include <cstring> //  memcpy, memset, strlen
#include <sys/time.h> //  gettimeofday
#include <unistd.h> //  close, STDIN_FILENO
#endif
#include <cstdint> //  uint8_t
#include <cstdio> //  printf
#include <cstdlib> //  free
#include <sys/stat.h> //  _stat64
#include <ctime> //  time

enum {
    cond_base_file = 100,
    cond_base_log = 200,
    cond_base_socket = 300,
    cond_base_channel = 400,
	cond_base_storage = 500,
    cond_base_driver = 1000
};

#if defined(_WIN32)
#define NEWLINE "\r\n"
#define NEWLINELEN 2
#define PATHDELIM "\\"
#define S_IRUSR _S_IREAD
#define S_ISDIR(x) ((x) & (_S_IFDIR))
#define S_ISREG(x) ((x) & (_S_IFREG))
#define WINSOCKVERSION 0x0202
#else
#if defined(__linux__) || defined(__APPLE__)
#define closesocket(x) ::close(x)
#else
#define SOMAXCONN 5
#endif
#define _stat64 stat
#define INVALID_SOCKET (-1)
#define NEWLINE "\n"
#define NEWLINELEN 1
#define PATHDELIM "/"
#define SOCKET_ERROR (-1)
#define WSAENOBUFS ENOBUFS
#define WSAENOTCONN ENOTCONN
#define WSAEWOULDBLOCK EWOULDBLOCK
#define WSAGetLastError() errno
#endif
#define HILO32(x) ((x << 24) | ((x & 0xFF00) << 8) | ((x & 0xFF0000) >> 8) | (x >> 24))
#define HILO64(x) ((x << 56) | ((x & 0xFF00) << 40) | ((x & 0xFF0000) << 24) | ((x & 0xFF000000) << 8) | ((x >> 8) & 0xFF000000) | ((x >> 24) & 0xFF0000) | ((x >> 40) & 0xFF00) | (x >> 56))

#if defined(_WIN32)
using socklen_t = int;
using ssize_t = int;
#else
#if defined(__linux__)
using SOCKET = size_t;
#else
using SOCKET = int;
#endif
#endif

#if !defined(_WIN32)
typedef struct systemtime {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
} SYSTEMTIME;
#endif

#if !defined(_WIN32)
void GetSystemTime(SYSTEMTIME* st);
#endif
void catstr(char** d, const char* s, size_t* len);

EXPORT void catmem(uint8_t** d, uint8_t* s, size_t len);
EXPORT void catstr(uint8_t** d, const char* s, size_t* len);
EXPORT int cmpstr(const char* d, char* s);
EXPORT bool datetimecheck(uint8_t* s, struct tm* tmOut);
EXPORT void datetimeclock(uint8_t* buf);
EXPORT uint8_t* derfix(uint8_t* p, uint8_t* s);
EXPORT void freeptr(uint8_t** ptr);
EXPORT char* ltrim(char* s);
EXPORT char* rtrim(char* s);
EXPORT void setptr(uint8_t** ptr, uint8_t* s, size_t len);
EXPORT char* tokstrx(char* s, const char* d, const char* x, char** p);
EXPORT char* tokstrq(char* s, const char* d, const char* x, char** p);
