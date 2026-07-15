# Исполняемый файл приложения
add_executable(passgen
    src/main.c
)

# Приватные заголовки (если в app/src/ есть свои локальные хедеры)
target_include_directories(passgen PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# Линкуем с нашей библиотекой
target_link_libraries(passgen PRIVATE passgen_lib)