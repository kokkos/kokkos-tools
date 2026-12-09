kp_add_executable_and_test(
    TARGET_NAME       test_space_time_stack_demangling
    SOURCE_FILE       test_demangling.cpp
    KOKKOS_TOOLS_LIBS kp_space_time_stack
)
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-Wrestrict" HAVE_RESTRICT_WARNING)
if(HAVE_RESTRICT_WARNING)
  target_compile_options(test_space_time_stack_demangling PRIVATE "-Wno-restrict")
endif()

kp_add_executable_and_test(
    TARGET_NAME       test_space_time_stack_deep_copy
    SOURCE_FILE       test_deep_copy.cpp
    KOKKOS_TOOLS_LIBS kp_space_time_stack
)
if(HAVE_RESTRICT_WARNING)
  target_compile_options(test_space_time_stack_deep_copy PRIVATE "-Wno-restrict")
endif()

if(KokkosTools_ENABLE_MPI)
  kp_add_executable_and_test(
      TARGET_NAME       test_threshold_with_imbalance
      SOURCE_FILE       test_threshold_with_imbalance.cpp
      KOKKOS_TOOLS_LIBS kp_space_time_stack
      RANKS             2
  )
  target_link_libraries(test_threshold_with_imbalance PRIVATE MPI::MPI_CXX)
  if(HAVE_RESTRICT_WARNING)
    target_compile_options(test_threshold_with_imbalance PRIVATE "-Wno-restrict")
  endif()
  set_property(
    TEST test_threshold_with_imbalance
    APPEND PROPERTY ENVIRONMENT "OMPI_ALLOW_RUN_AS_ROOT=1;OMPI_ALLOW_RUN_AS_ROOT_CONFIRM=1"
  )
endif()

# Standalone multithreaded stress test. It compiles the tool source directly
# (no Kokkos/GTest main)
add_executable(test_space_time_stack_multithreaded test_multithreaded.cpp)
find_package(Threads REQUIRED)
target_link_libraries(test_space_time_stack_multithreaded PRIVATE Threads::Threads)
if(KokkosTools_ENABLE_MPI)
  target_link_libraries(test_space_time_stack_multithreaded PRIVATE MPI::MPI_CXX)
endif()
add_test(NAME test_space_time_stack_multithreaded
         COMMAND $<TARGET_FILE:test_space_time_stack_multithreaded>)
