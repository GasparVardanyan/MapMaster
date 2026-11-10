set_source_files_properties (
	include/MapMaster/Tanki/PropCPUResourceManager.inl
	include/MapMaster/Tanki/PropGPUResourceManager.inl
	PROPERTIES
		LANGUAGE CXX
)

add_library (MapMaster_Module_TankiCore SHARED
	include/MapMaster/Tanki/Map.hpp
	include/MapMaster/Tanki/MapRenderer.hpp
	include/MapMaster/Tanki/PrimitiveFactory.hpp
	include/MapMaster/Tanki/PropCPUResourceManager.hpp
	include/MapMaster/Tanki/PropCPUResourceManager.inl
	include/MapMaster/Tanki/PropGPUResourceManager.hpp
	include/MapMaster/Tanki/PropGPUResourceManager.inl
	include/MapMaster/Tanki/PropLibrary.hpp
	include/MapMaster/Tanki/PropMetaData.hpp
	include/MapMaster/Tanki/ResourceSettings.hpp
	include/MapMaster/Tanki/Exception.hpp
	src/Map.cpp
	src/PropLibrary.cpp
	src/PropMetaData.cpp
	src/Exception.cpp
)

include (MapMasterBuildUtils)

MapMaster_Build_ModuleConfig (MapMaster_Module_TankiCore)

target_link_libraries (MapMaster_Module_TankiCore PRIVATE
	MapMaster_Module_CoreUtils
)

target_link_libraries (MapMaster_Module_TankiCore PRIVATE
	MapMaster_External_TBB
	MapMaster_External_Assimp
	MapMaster_External_PugiXML
	MapMaster_External_STB
)

target_include_directories (MapMaster_Module_TankiCore PUBLIC include)
