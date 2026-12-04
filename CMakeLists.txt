cmake_minimum_required(VERSION 4.3)
project(app_mnsr_digital C)

set(CMAKE_C_STANDARD 11)

add_executable(app_mnsr_digital main.c)
add_executable(test_gamificacao test_gamificacao.c)
enable_testing()
add_test(NAME gamificacao_smoke COMMAND test_gamificacao)