find_package(Boost REQUIRED)
find_package(Threads REQUIRED)

add_executable(boost_lockfree
    main.cpp
)

# Boost.Lockfree 是 header-only，Boost::boost 只是把头文件目录带进来
target_link_libraries(boost_lockfree PRIVATE Boost::boost Threads::Threads)
