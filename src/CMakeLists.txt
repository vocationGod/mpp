add_library(mpp)
add_library(mpp::mpp ALIAS mpp)

target_sources(mpp
    PRIVATE
        Frame.cpp
        Fragment.cpp

        Camera.cpp
        Encoder.cpp
        Decoder.cpp
        Processor.cpp
        RTSPServer.cpp
        
        Factory.cpp
        Library.cpp
        PluginLoader.cpp
)

target_include_directories(mpp
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/mpp> 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
        $<INSTALL_INTERFACE:include>
)

install(TARGETS mpp
    EXPORT mppTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)