cmake_minimum_required(VERSION 3.24)

project(tclisp LANGUAGES C)

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(WARNING_FLAGS
  -Wall
  -Wextra
  -Wpedantic
  -Wimplicit-fallthrough
  -Wint-conversion                    
  -Wimplicit-fallthrough              
  -Wshadow                            
  -Wcast-qual                         
  -Wdouble-promotion                  
  -Wformat=2                          
  -Wno-format-nonliteral 	            
  -Winit-self                         
  -Wstrict-prototypes                 
  -Wswitch-default                    
  -Wswitch-enum                       
  -Wundef                             
  -Wunused-macros                     
  -Wwrite-strings                     
  -Wcast-align                        
  -Wunreachable-code                  
  -Wpointer-arith                     
  -Wnull-dereference
)

# default to debug build if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ==== EXECUTABLE ====
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(tclisp
  src/main.c
  src/arena.c
)

# compile flags
if(NOT MSVC)
  target_compile_options(tclisp PRIVATE ${WARNING_FLAGS})

  # minimize binary size on minimum size builds
  target_compile_options(tclisp PRIVATE
    $<$<CONFIG:MinSizeRel>:-Os>
    $<$<CONFIG:MinSizeRel>:-ffunction-sections>
    $<$<CONFIG:MinSizeRel>:-fdata-sections>
  )

  target_link_options(tclisp PRIVATE
    $<$<CONFIG:MinSizeRel>:-Wl,--gc-sections>
    $<$<CONFIG:MinSizeRel>:-s>
  )

  # ubsan and asan on debug builds
  target_compile_options(tclisp PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
    $<$<CONFIG:Debug>:-g3>
  )

  target_link_options(tclisp PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
  )
endif()


# link time optimization
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported)
if(ipo_supported)
  set_property(TARGET tclisp PROPERTY
    INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

# ==== RUN ====
add_custom_target(run
  # ALL
  COMMAND $<TARGET_FILE:tclisp>
  DEPENDS
  tclisp
  WORKING_DIRECTORY
  "${DIST_DIR}"
)

# ==== LINT ====
get_target_property(TCLISP_SOURCES tclisp SOURCES)
list(FILTER TCLISP_SOURCES INCLUDE REGEX "[.]c$")

add_custom_target(clang-tidy
  COMMAND clang-tidy
  "-p=${CMAKE_BINARY_DIR}"
  "--checks=-*,clang-analyzer-*,bugprone-*"
  "--header-filter=/src/.*[.]h$"
  ${TCLISP_SOURCES}
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
  COMMENT "Running clang-tidy"
  VERBATIM
)

add_custom_target(cppcheck
  COMMAND "${CMAKE_COMMAND}" -E env "NO_COLOR=1" cppcheck
  "--project=${CMAKE_BINARY_DIR}/compile_commands.json"
  "--file-filter=${CMAKE_CURRENT_SOURCE_DIR}/src/*"
  "--enable=warning,performance,portability"
  "--std=c89"
  "--inline-suppr"
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
  COMMENT "Running cppcheck"
  VERBATIM
)
