add_library(MppCore)
add_library(mpp::core ALIAS MppCore)

target_sources(MppCore
    PRIVATE
        frame.cpp
        library.cpp
        fragment.cpp
        pluginloader.cpp
)

target_include_directories(MppCore
    PRIVATE 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/mpp/core> 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/mpp> 
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    PUBLIC
        $<INSTALL_INTERFACE:include>
)

install(TARGETS MppCore
    EXPORT mppTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)