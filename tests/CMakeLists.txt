# 1. C++20 smoke test to verify that the public headers compile in C++ mode (no leaked C-only syntax)

set(CPP_SMOKE_SRC "${CMAKE_CURRENT_BINARY_DIR}/smoke_cpp.cpp")
file(WRITE "${CPP_SMOKE_SRC}"
  "#include <lleng.h>\n"
  "#include <lleng.hpp>\n"
  "int main() { return 0; }\n"
)

add_executable(test_cpp_header_compat)
target_sources(test_cpp_header_compat
  PRIVATE
    "${CPP_SMOKE_SRC}"
)
target_link_libraries(test_cpp_header_compat
  PRIVATE
    lleng::lleng
)
target_compile_features(test_cpp_header_compat PRIVATE cxx_std_20)
target_compile_options(test_cpp_header_compat
  PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX /permissive->
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Werror -pedantic>
)

add_test(NAME cpp_header_compat
  COMMAND test_cpp_header_compat
)

# 2. Student unit tests using <utest.h>

add_executable(test_student)
target_sources(test_student
  PRIVATE
    test_student.c
)
target_link_libraries(test_student
  PRIVATE
    lleng::lleng
    lleng::UTest
)
target_compile_features(test_student PRIVATE c_std_23)
target_compile_options(test_student
  PRIVATE
    $<$<C_COMPILER_ID:MSVC>:/W4 /WX>
    $<$<C_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Werror -pedantic>
)
add_test(NAME student
  COMMAND test_student
)

if(LLENG_ENABLE_AUTHORING)
  add_executable(test_author)
  target_sources(test_author
    PRIVATE
      test_author.c
  )
  target_link_libraries(test_author
    PRIVATE
      lleng::lleng-author
      lleng::UTest
  )
  target_compile_features(test_author PRIVATE c_std_23)
  target_compile_features(test_author
    PRIVATE
      LLENG_ENABLE_AUTHORING
  )
  target_compile_options(test_author
    PRIVATE
      $<$<C_COMPILER_ID:MSVC>:/W4 /WX>
      $<$<C_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Werror -pedantic>
  )
  add_test(NAME author
    COMMAND test_author
  )
endif()