# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/diskio.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/ff.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/ffconf.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/sleep.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/xilffs.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/xilffs_config.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/xilrsa.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/xiltimer.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/include/xtimer_config.h"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/lib/libxilffs.a"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/lib/libxilrsa.a"
  "/home/luciano/Escritorio/Digital_proyecto_principal/parte_vitis/platform/zynq_fsbl/zynq_fsbl_bsp/lib/libxiltimer.a"
  )
endif()
