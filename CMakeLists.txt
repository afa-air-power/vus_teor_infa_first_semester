cmake_minimum_required(VERSION 4.4)
project(c C)

set(CMAKE_C_STANDARD 11)


add_executable(task1 ефыл1.c)
add_executable(task2 task2.c)
target_link_libraries(task2 m)
add_executable(task3 task3.c)
target_link_libraries(task3 m)
add_executable(task4 task4.c)
add_executable(task5 task5.c)
add_executable(task6 task6.c)
add_executable(task7 task7.c)
add_executable(task8 task8.c)
add_executable(task9 task9.c)
add_executable(task10 task10.c)
add_executable(task11 task11.c)
add_executable(ssuplab3 lab3.c
        )
add_executable(rk_part2
        rk_part2.c
     )
add_executable(rk_part2_3

        rk_part2_3.c)