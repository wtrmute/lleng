# Create a reusable function to specify the common sources
function(lleng_target_configure TargetName)
  # Register common source files to both lleng and lleng-author
  target_sources(${TargetName}
    PRIVATE
      lleng_api.c
      lleng_internal.h

    INTERFACE
      FILE_SET interfaceHeaders
      TYPE HEADERS
      BASE_DIRS ../include
      FILES
        ../include/lleng.hpp

    PUBLIC
      FILE_SET publicHeaders
      TYPE HEADERS
      BASE_DIRS ../include
      FILES
        ../include/lleng.h
  )
  # Link with common dependencies
  # NOTE: linking against OBJECT and INTERFACE libraries must be done using $<BUILD_INTERFACE:libname>
  # target_link_libraries(${TargetName}
  #   PRIVATE
  #     $<BUILD_INTERFACE:???>
  # )
  # Require C23
  target_compile_features(${TargetName} PRIVATE c_std_23)
  # Define preprocessor symbols:
  # 1. LLENG_STATIC means the library is being compiled or was compiled as a static library (.a / .lib)
  # 2. LLENG_EXPORTS means the library is being compiled as a dynamic library (.so / .dylib / .dll)
  # 3. LLENG_THREADSAFE means the library is being compiled or was compiled with mutexes enabled
  target_compile_definitions(${TargetName}
    PRIVATE
      $<$<BOOL:${BUILD_SHARED_LIBS}>:LLENG_EXPORTS>

    PUBLIC
      $<$<NOT:$<BOOL:${BUILD_SHARED_LIBS}>>:LLENG_STATIC>
      $<$<BOOL:${LLENG_THREADSAFE}>:LLENG_THREADSAFE>
  )
  # Hide all symbols except those decorated with LLENG_API in the public header
  set_target_properties(${TargetName} PROPERTIES
    C_VISIBILITY_PRESET hidden
    VISiBILITY_INLINES_HIDDEN ON
    POSITION_INDEPENDENT_CODE ON
  )
  # Set compiler flags to increase warning level during development
  target_compile_options(${TargetName}
    PRIVATE
      $<$<C_COMPILER_ID:MSVC>:/W4 /WX>
      $<$<C_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Werror -pedantic>
  )
endfunction()

# Create the library targets

# This is the student library; it only contains the student functionality even if LLENG_ENABLE_AUTHORING is ON

add_library(lleng)
add_library(lleng::lleng ALIAS lleng)
lleng_target_configure(lleng)

if(${LLENG_ENABLE_AUTHORING})
  add_library(lleng-author)
  add_library(lleng::lleng-author ALIAS lleng-author)
  # The same configuration as lleng, above
  lleng_target_configure(lleng-author)
  # Additionally, depend on the author-only source files
  target_sources(lleng-author
    PRIVATE
      lleng_author.c
  )
  # LLENG_ENABLE_AUTHORING means this target is being compiled with authoring extensions
  target_compile_definitions(lleng-author
    PRIVATE
      LLENG_ENABLE_AUTHORING
  )
endif()