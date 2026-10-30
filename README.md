## Ettaledis — Redis-lite clone

   ,ggggggg,                                                                     
 ,dP""""""Y8b   I8      I8               ,dPYb,               8I                 
 d8'    a  Y8   I8      I8               IP'`Yb               8I                 
 88     "Y8P'8888888888888888            I8  8I  gg           8I   gg            
 `8baaaa        I8      I8               I8  8'  ""           8I   ""            
,d8P""""        I8      I8     ,gggg,gg  I8 dP   gg     ,gggg,8I   gg     ,g,    
d8"             I8      I8    dP"  "Y8I  I8dP    88    dP"  "Y8I   88    ,8'8,   
Y8,            ,I8,    ,I8,  i8'    ,8I  I8P     88   i8'    ,8I   88   ,8'  Yb  
`Yba,,_____,  ,d88b,  ,d88b,,d8,   ,d8b,,d8b,_ _,88,_,d8,   ,d8b,_,88,_,8'_   8) 
  `"Y8888888  8P""Y8  8P""Y8P"Y8888P"`Y88P'"Y888P""Y8P"Y8888P"`Y88P""Y8P' "YY8P8P


*My way to learn Redis*

## Roadmap to follow

### In-memory hash map + TCP server

Build the core `std::unordered_map` store guarded by a single mutex, and a basic TCP server (POSIX sockets or epoll) that accepts connections and parses a simple line-based protocol: `SET key value`, `GET key`, `DEL key`. No concurrency optimization yet — just get client-to-store round trips working end to end.

On day 1: create the store class which wraps up a hash map. Methods: `set`, `get`, `del`.

```
┌──────────────────────────────────────┐
│         Your server process           │
│                                        │
│   Store store;   ← one instance,      │
│                     lives in memory   │
│         ↑                             │
│         │ calls store.set() / .get()  │
│         │                             │
│   TCP server loop:                    │
│     accept() a client connection      │
│     read bytes → "SET foo bar"        │
│     parse into command + args         │
│     call store.set("foo", "bar")      │
│     write response back → "OK"        │
└──────────────────────────────────────┘
              ↑ TCP connection
              │
   ┌──────────┴─────────────┐
   │   Client (anyone)      │
   │  - telnet, for testing │
   │  - a CLI you write     │
   │  - later: your Go      │
   │    ingestion service   │
   └────────────────────────┘
```

### Documentation for C++ networking

- https://beej.us/guide/bgnet/html/#system-calls-or-bust
- https://www.geeksforgeeks.org/cpp/socket-programming-in-cpp/

### Request handling

Client sends a request to the server via sockets. This request is then passed to a mini "compiler":

1. Tokenize the string
2. Dispatch on the first token (keyword: `set`, `get`, `del`)
3. Check the command matches the expected number of arguments (arity)
4. If valid, call the matching `Store` method

```
tokenize → check keyword → check arity → dispatch
```

### The language rules

```
SET key value → keyword + 2 more tokens (key, value) → arity 2
GET key       → keyword + 1 more token (key)          → arity 1
DEL key       → keyword + 1 more token (key)           → arity 1
exit
```

### Build (CMake)

```bash
mkdir build && cd build
cmake ..
make
```

Run from `build/`:

```bash
./server
./client
```

### Adding new files later

Add the new `.cpp` to the relevant list in `CMakeLists.txt` (e.g. a new `src/expiry.cpp` goes into `COMMON_SOURCES` if both need it, or directly into `add_executable(server ...)` if it's server-only), then re-run:

```bash
cmake ..
make
```

### First phase

Client can only send one request per connection.

### Second phase

Single connect → single request/response cycle → close.

Algo for supporting multiple req/res with one client:

```cpp
while (true) {                          // outer: accept new clients
    accept a client
    while (true) {                      // inner: handle many requests from THIS client
        recv() from client
        if (bytes_received == 0) break; // client disconnected
        process command(s), send response(s)
    }
    close(client_fd);                   // only close once inner loop ends
}
```

#### Figlet Art for the banner 

the idea is to generate the banner once, outside your program, and embed it as a string.

We could use A figlet library for C++ such as libfiglet, but pulling in a dependency just to print a banner isn’t worth it, and the client side would then need figlet installed on every machine.A pre-generated string has no dependencies.

1 - Run figlet in your terminal (`sudo apt install figlet` if not installed):

`figlet Ettalidis-client`

2- Paste the output into client code as a raw string literal, so the backslashes and quotes figlet produces don’t need escaping:

```cpp
   const char* BANNER = R"(
     your figlet output here
   )";
```

Everything between R"( and )" is taken literally, including newlines.

3- Print it once at startup, before the input loop:

```cpp
   std::cout << BANNER << std::endl;
```