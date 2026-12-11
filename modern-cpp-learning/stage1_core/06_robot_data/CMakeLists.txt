add_executable(robot_data
    main.cpp
)

target_link_libraries(robot_data
    PRIVATE pthread
)