get_filename_component(_EQUINOX_LOGGER_PREFIX "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)

if(NOT TARGET EquinoxLogger)
    add_library(EquinoxLogger UNKNOWN IMPORTED)
    set_target_properties(EquinoxLogger PROPERTIES
        IMPORTED_LOCATION "${_EQUINOX_LOGGER_PREFIX}/lib/@EQUINOX_LOGGER_LIBRARY_FILENAME@"
        INTERFACE_INCLUDE_DIRECTORIES "${_EQUINOX_LOGGER_PREFIX}/include"
        INTERFACE_COMPILE_FEATURES cxx_std_17
    )
    if(@EQUINOX_LOGGER_BUILD_STATIC@)
        if(NOT TARGET EquinoxLogger::fmt)
            add_library(EquinoxLogger::fmt STATIC IMPORTED)
            set_target_properties(EquinoxLogger::fmt PROPERTIES
                IMPORTED_LOCATION "${_EQUINOX_LOGGER_PREFIX}/lib/EquinoxLogger/libfmt.a"
            )
        endif()
        set_property(TARGET EquinoxLogger PROPERTY INTERFACE_LINK_LIBRARIES EquinoxLogger::fmt)
    else()
        set_property(TARGET EquinoxLogger PROPERTY INTERFACE_COMPILE_DEFINITIONS EQUINOX_SHARED_SHARED_LIB)
    endif()
endif()
unset(_EQUINOX_LOGGER_PREFIX)