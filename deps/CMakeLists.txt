# Build all dependencies as OBJECT targets

# 1. utest.h

add_library(dep_UTest INTERFACE) # utest.h is header-only
add_library(lleng::UTest ALIAS dep_UTest)
target_sources(lleng::UTest
  INTERFACE
    FILE_SET HEADERS
    BASE_DIRS utest.h
    FILES
      utest.h/utest.h
)