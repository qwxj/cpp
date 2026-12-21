
cmake_minimum_required(VERSION 3.16)

project(linux_network_learning)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -O0 -g)

# file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
#    "01_socket/*.cpp"
#    "02_io_multiplexing/*.cpp"
#    "03_epoll_modes/*.cpp"
#    "04_event_notification/*.cpp"
#    "05_tcp_epoll_server/*.cpp"
#)

add_executable(tcp_server 01_socket/tcp_server.cpp)
add_executable(tcp_client 01_socket/tcp_client.cpp)
add_executable(select_demo 02_io_multiplexing/select_demo.cpp)
add_executable(poll_demo 02_io_multiplexing/poll_demo.cpp)
add_executable(epoll_server 02_io_multiplexing/epoll_server.cpp)
add_executable(epoll_server_et 02_io_multiplexing/epoll_server_et.cpp)
add_executable(nonblocking_demo 03_epoll_modes/nonblocking_demo.cpp)
add_executable(epollout_demo 03_epoll_modes/epollout_demo.cpp)
add_executable(epoll_send_buffer 03_epoll_modes/epoll_send_buffer.cpp)
add_executable(epoll_mod_demo 03_epoll_modes/epoll_mod_demo.cpp)
add_executable(epoll_et 03_epoll_modes/epoll_et.cpp)
add_executable(epoll_lt 03_epoll_modes/epoll_lt.cpp)
add_executable(eventfd_demo 04_event_notification/eventfd_demo.cpp)
add_executable(eventfd_epoll_demo 04_event_notification/eventfd_epoll_demo.cpp)


foreach(SOURCE ${SOURCES})

    get_filename_component(TARGET_NAME ${SOURCE} NAME_WE)

    string(REPLACE "/" "_" TARGET_NAME ${SOURCE})
    string(REPLACE ".cpp" "" TARGET_NAME ${TARGET_NAME})

    add_executable(${TARGET_NAME} ${SOURCE})

endforeach()
