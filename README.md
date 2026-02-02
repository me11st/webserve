webserv/
│
├── src/
│   ├── main.cpp
│   │
│   ├── server/
│   │   ├── Server.cpp
│   │   ├── Server.hpp
│   │   ├── Socket.cpp
│   │   ├── Socket.hpp
│   │   ├── EventLoop.cpp      (poll/epoll abstraction)
│   │   ├── EventLoop.hpp
│   │
│   ├── http/
│   │   ├── HttpRequest.cpp
│   │   ├── HttpRequest.hpp
│   │   ├── HttpResponse.cpp
│   │   ├── HttpResponse.hpp
│   │   ├── HttpParser.cpp     (headers, chunked decoding)
│   │   ├── HttpParser.hpp
│   │   ├── CgiHandler.cpp
│   │   ├── CgiHandler.hpp
│   │
│   ├── config/
│   │   ├── Config.cpp
│   │   ├── Config.hpp
│   │   ├── ConfigParser.cpp
│   │   ├── ConfigParser.hpp
│   │
│   ├── utils/
│   │   ├── StringUtils.cpp
│   │   ├── StringUtils.hpp
│   │   ├── FileUtils.cpp
│   │   ├── FileUtils.hpp
│   │   ├── Logger.cpp
│   │   ├── Logger.hpp
│
├── includes/                  (headers copied in parallel structure)
│
├── config/                    (your test config files)
│   ├── default.conf
│
├── Makefile
└── README.md
curl http://127.0.0.1:8080/