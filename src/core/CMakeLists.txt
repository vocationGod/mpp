add_library(mpp)
add_library(mpp::mpp ALIAS mpp)

target_sources(mpp
    PRIVATE
        frame.cpp
        camera.cpp
        window.cpp
        decoder.cpp
        encoder.cpp
        library.cpp
        fragment.cpp
        pluginloader.cpp
        pluginfactory.cpp
)

target_include_directories(mpp
    PRIVATE 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/mpp/core> 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/mpp> 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    PUBLIC
        $<INSTALL_INTERFACE:include>
)

install(TARGETS mpp
    EXPORT mppTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)