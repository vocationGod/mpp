##
function(mpp_add_demo filename)
    ## 获取文件路径
    set(filepath "${CMAKE_CURRENT_SOURCE_DIR}/${filename}.cpp")

    ## 检测文件是否存在
    if(NOT EXISTS "${filepath}")
        message(FATAL_ERROR "Source file not found: ${filepath}")
    endif()

    ## 生成可执行文件
    add_executable(${filename} "${filepath}")

    ## 链接库文件
    target_link_libraries(${filename} PRIVATE mpp::mpp)

    ## 设置RPATH
    set_target_properties(${filename} PROPERTIES BUILD_RPATH "$ORIGIN/../lib" INSTALL_RPATH "$ORIGIN/../lib")
endfunction()

##
mpp_add_demo(Camera)

##
mpp_add_demo(Encoder)

##
mpp_add_demo(Decoder)

##
mpp_add_demo(Processor)

##
mpp_add_demo(RTSPServer)