# указывайте последнюю доступную вам версию CMake

cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# название проекта
project(DataStructure)

# затем следует список инструкций для подключения проектов из подкаталогов

include(cmake/function.cmake)         # подхватываем функции, реализованные в файле function.cmake
                                      # для простоты мы объединили наборы команд для создания статической библиотеки
								      # и для создания исполняемого проекта в отдельные функции

add_subdirectory(lib_algorithms)      # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_easy_example
add_subdirectory(lib_vector)          # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_vector
add_subdirectory(main)                # подключаем дополнительный CMakeLists.txt из подкаталога с именем main
add_subdirectory(lib_stack_on_mass)   # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_stack_on_mass
add_subdirectory(lib_queue)   	      # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_queue
add_subdirectory(lib_bitfield)        # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_bitfield
add_subdirectory(lib_doubly_linked_list)        # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_doubly_linked_list
add_subdirectory(lib_disjoint_set_union)        # подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_disjoint_set_union
add_subdirectory(lib_set)             		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_set
add_subdirectory(lib_list)            		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_list
add_subdirectory(lib_stack_on_list)            		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_stack_on_list
add_subdirectory(lib_queue_on_list)            		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_queue_on_list
add_subdirectory(lib_multistack)            		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_multistack
add_subdirectory(lib_expression)            		# подключаем дополнительный CMakeLists.txt из подкаталога с именем lib_expression
option(BTEST "build test?" YES)        # указываем подключаем ли google-тесты (ON или YES) или нет (OFF или NO)

if(BTEST)                             # если тесты подключены         
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory("third_party/gtest" EXCLUDE_FROM_ALL)
    enable_testing()
    add_subdirectory(tests)
endif()


