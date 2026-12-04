add_library (MapMaster_Module_Tanki INTERFACE)

add_subdirectory (
	${CMAKE_CURRENT_LIST_DIR}/modules/Core
	${CMAKE_CURRENT_BINARY_DIR}/MapMaster_Module_TankiCore
)

if (MAPMASTER_3D_BACKEND_RAYLIB)
	add_subdirectory (
		${CMAKE_CURRENT_LIST_DIR}/modules/RaylibBackend
		${CMAKE_CURRENT_BINARY_DIR}/MapMaster_Module_TankiRaylibBackend
	)
endif ()

if (MAPMASTER_3D_BACKEND_R3D)
	add_subdirectory (
		${CMAKE_CURRENT_LIST_DIR}/modules/R3DBackend
		${CMAKE_CURRENT_BINARY_DIR}/MapMaster_Module_TankiR3DBackend
	)
endif ()

target_link_libraries (MapMaster_Module_Tanki INTERFACE
	MapMaster_Module_TankiCore
	MapMaster_Module_TankiRaylibBackend
	MapMaster_Module_TankiR3DBackend
)
