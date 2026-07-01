add_executable(demo_basic         demo_basic.cpp)
add_executable(demo_pipeline      demo_pipeline.cpp)
add_executable(demo_language      demo_language.cpp)

foreach(tgt demo_basic demo_pipeline demo_language)
    target_link_libraries(${tgt} PRIVATE cmt_nexus)
endforeach()
