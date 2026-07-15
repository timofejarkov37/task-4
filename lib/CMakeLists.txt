# Библиотека с основными функциями генератора паролей
add_library(passgen_lib 
    src/args.c
    src/passgen.c
)

# Публичные заголовки (доступны тем, кто линкуется с библиотекой)
# Убедитесь, что args.h и passgen.h лежат в папке lib/include/
target_include_directories(passgen_lib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Имя выходного файла
set_target_properties(passgen_lib PROPERTIES OUTPUT_NAME passgen)

# Убираем приставку "lib" для Windows (будет passgen.dll, а не libpassgen.dll)
set_target_properties(passgen_lib PROPERTIES PREFIX "")

# if(WIN32 AND BUILD_SHARED_LIBS)
#     target_sources(passgen_lib PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib.def")
# endif()