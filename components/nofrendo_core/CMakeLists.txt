# Build the portable Nofrendo core from the pinned Espressif submodule.
set(NOFRENDO_ROOT "${CMAKE_CURRENT_LIST_DIR}/../esp32-nesemu/components/nofrendo")

file(GLOB_RECURSE NOFRENDO_SOURCES CONFIGURE_DEPENDS
    "${NOFRENDO_ROOT}/*.c"
)

idf_component_register(
    SRCS ${NOFRENDO_SOURCES}
    INCLUDE_DIRS
        "${NOFRENDO_ROOT}"
        "${NOFRENDO_ROOT}/cpu"
        "${NOFRENDO_ROOT}/libsnss"
        "${NOFRENDO_ROOT}/nes"
        "${NOFRENDO_ROOT}/sndhrdw"
    REQUIRES freertos
)

target_compile_options(${COMPONENT_LIB} PRIVATE
    -Wno-error=char-subscripts
    -Wno-error=attributes
)
