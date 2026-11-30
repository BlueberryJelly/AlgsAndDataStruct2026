set(LAB_NAME lab_3)

find_package(OpenMP REQUIRED)

add_executable(${LAB_NAME} main.cpp)
target_link_libraries(${LAB_NAME}
    PRIVATE
    random_generator
    bubble_sort
    comb_sort
    heap_sort
    serialize
    OpenMP::OpenMP_CXX
)
