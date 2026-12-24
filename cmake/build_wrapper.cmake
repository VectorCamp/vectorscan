if (MSVC)
    find_program(POWERSHELL_EXE NAMES powershell pwsh REQUIRED)
    find_program(LLVM_NM NAMES llvm-nm REQUIRED)
    find_program(LLVM_OBJCOPY NAMES llvm-objcopy REQUIRED)
elseif (WINDOWS)
    set(LIBC "libucrtbase.a")
    set(LIBCSYMS ${LIBC}.syms)
    add_custom_target(${LIBCSYMS} COMMAND ${CMAKE_COMMAND} -E env "PATH=C:\\msys64\\ucrt64\\bin;C:\\msys64\\usr\\bin;%PATH%"
	              bash ${CMAKE_MODULE_PATH}/libcsyms.sh ${CMAKE_C_COMPILER} ${LIBC} ${LIBCSYMS} -j
                      WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
else()
    set(LIBC "libc.so.6")
    set(LIBCSYMS ${LIBC}.syms)
    add_custom_target(${LIBCSYMS} COMMAND bash ${CMAKE_MODULE_PATH}/libcsyms.sh ${CMAKE_C_COMPILER} ${LIBC} ${LIBCSYMS} -D
                      WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

function(add_fat_component component objects compile_flags sources isPIC)
    if (MSVC)
        add_library(${objects} OBJECT ${sources})
        set_target_properties(${objects} PROPERTIES
            COMPILE_FLAGS "${compile_flags}"
            POSITION_INDEPENDENT_CODE ${isPIC})
        add_custom_target(rename_${objects} ALL
            COMMAND ${POWERSHELL_EXE} -NoProfile -ExecutionPolicy Bypass -File
                    ${CMAKE_MODULE_PATH}/fat_rename.ps1
                    -prefix ${component}
                    -keepfile ${CMAKE_MODULE_PATH}/keep.syms.in
                    -objdir ${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${objects}.dir
                    -nm ${LLVM_NM}
                    -objcopy ${LLVM_OBJCOPY}
            COMMENT "COFF symbol rename for ${component} fat-runtime variant"
            VERBATIM)
        add_dependencies(rename_${objects} ${objects})
        set_property(GLOBAL APPEND PROPERTY FAT_RENAME_TARGETS rename_${objects})
        return()
    endif ()
    if (WINDOWS)
	set(BUILD_WRAPPER "${PROJECT_SOURCE_DIR}/cmake/build_wrapper_mingw.sh")
	if (MSYS OR MINGW)
			find_program(BASH_EXECUTABLE bash REQUIRED)
            set(BUILD_WRAPPER "${BASH_EXECUTABLE} ${PROJECT_SOURCE_DIR}/cmake/build_wrapper_mingw.sh")
	endif()
    else()
        set(BUILD_WRAPPER "${PROJECT_SOURCE_DIR}/cmake/build_wrapper.sh")
    endif()
    set(KEEPSYMS "${CMAKE_MODULE_PATH}/keep.syms.in")
    add_library(${objects} OBJECT ${sources})
    add_dependencies(${objects} ${LIBCSYMS})
    set_target_properties(${objects} PROPERTIES
        COMPILE_FLAGS "${compile_flags}"
	POSITION_INDEPENDENT_CODE ${isPIC}
	RULE_LAUNCH_COMPILE "${BUILD_WRAPPER} ${component} ${KEEPSYMS} ${LIBCSYMS}"
        )
endfunction()
