set(GWENESIS_DIR "${CMAKE_CURRENT_LIST_DIR}/../src")

idf_component_register(
    SRCS
        "main.c"
        "${GWENESIS_DIR}/bus/gwenesis_bus.c"
        "${GWENESIS_DIR}/bus/rom_manager.c"
        "${GWENESIS_DIR}/cpus/M68K/m68kcpu.c"
        "${GWENESIS_DIR}/cpus/Z80/Z80.c"
        "${GWENESIS_DIR}/io/gwenesis_io.c"
        "${GWENESIS_DIR}/savestate/gwenesis_savestate.c"
        "${GWENESIS_DIR}/sound/gwenesis_sn76489.c"
        "${GWENESIS_DIR}/sound/ym2612.c"
        "${GWENESIS_DIR}/sound/z80inst.c"
        "${GWENESIS_DIR}/vdp/gwenesis_vdp_gfx.c"
        "${GWENESIS_DIR}/vdp/gwenesis_vdp_mem.c"

    INCLUDE_DIRS
        "."
        "${GWENESIS_DIR}/bus"
        "${GWENESIS_DIR}/cpus/M68K"
        "${GWENESIS_DIR}/cpus/Z80"
        "${GWENESIS_DIR}/io"
        "${GWENESIS_DIR}/savestate"
        "${GWENESIS_DIR}/sound"
        "${GWENESIS_DIR}/vdp"

    REQUIRES driver fatfs sdmmc nofrendo_core
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE
    GNW_TARGET_MARIO=0
    GNW_TARGET_ZELDA=0
    GNW_ROM_FROM_SD=1
)
