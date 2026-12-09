# include "MapMaster/Tanki/MapRendererR3DBackend.hpp"

# include <algorithm>
# include <cassert>
# include <iostream>
# include <map>
# include <memory>
# include <stdexcept>
# include <string>
# include <utility>
# include <execution>

# include <raylib.h>
# include <raymath.h>
# include <r3d/r3d_draw.h>
# include <r3d/r3d_material.h>

# include "MapMaster/Tanki/Map.hpp"
# include "MapMaster/Tanki/PropLibrary.hpp"
# include "MapMaster/Tanki/PropGPUResourceManager.hpp"
# include "MapMaster/Tanki/PropMetaData.hpp"
# include "r3d/r3d_instance.h"

using namespace MapMaster::Tanki;


static constexpr R3D_InstanceFlags kFlags =
    R3D_INSTANCE_POSITION | R3D_INSTANCE_ROTATION | R3D_INSTANCE_SCALE;

void MapRendererR3DBackend::loadScene (float scale) {
	m_sceneObjects = {};

	const auto & raylibMeshResources = m_gpuResourceManager->meshResources ();
	const auto & raylibTextureResources = m_gpuResourceManager->textureResources ();
	const auto & raylibSpriteResources = m_gpuResourceManager->spriteResources ();

	const auto & propLibraries = m_gpuResourceManager->propLibraries ();

	for (const auto & [libraryName, groups] : m_map->mapObjects ()) {
		const PropLibrary & library = * propLibraries.at (libraryName);
		const std::map <std::string, PropLibrary::Group> & libraryGroups = library.groups ();

		for (const auto & [groupName, props] : groups) {
			const PropLibrary::Group & group = libraryGroups.at (groupName);

			for (const auto & [propName, propInfo] : props) {
				if (true == group.meshes.contains (propName)) {
					const PropLibrary::PropMesh & propMesh = group.meshes.at (propName);
					const std::string meshFile = propMesh.file;

					const GPUResourceManager::MeshResource & raylibMeshResource = raylibMeshResources.at (libraryName).at (meshFile);
					const PropMetaData::Mesh::Collider & collider = raylibMeshResource.meta->collider;

					for (const Map::MapObject & mapObject : propInfo) {
						std::string textureName = mapObject.textureName;
						std::string textureFile;
						if (true == textureName.empty ()) {
							textureFile = raylibMeshResource.meta->textureFile;
						}
						else {
							textureFile = propMesh.textures.at (textureName);
						}

						textureFile = library.getActualTextureFileName (textureFile);

						const GPUResourceManager::TextureResource & raylibTextureResource = raylibTextureResources.at (libraryName).at (textureFile);

						const Matrix transform = MatrixMultiply (
							MatrixMultiply (
								MatrixRotateZ (
									// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
									static_cast <float> (mapObject.rotationZ)
								),
								MatrixTranslate (
									static_cast <float> (mapObject.positionX),
									static_cast <float> (mapObject.positionY),
									static_cast <float> (mapObject.positionZ)
								)
							),
							MatrixScale (scale, scale, scale)
						);

						SceneMesh sceneMesh = {
							.transform = transform,
							.mesh = raylibMeshResource.mesh,
							.texture = raylibTextureResource.texture,
							.material = R3D_GetDefaultMaterial ()
						};
						// NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
						sceneMesh.material.albedo.texture = * sceneMesh.texture;

						auto iCIt = std::find_if (std::execution::par_unseq, m_scene.instances.begin (), m_scene.instances.end (), [mesh = raylibMeshResource.mesh, texture = raylibTextureResource.texture] (const InstanceCollection & c) -> bool {
								return c.mesh == mesh && c.texture == texture;
						});
						if (m_scene.instances.end () != iCIt) {
							iCIt->positions.emplace_back (mapObject.positionX * scale, mapObject.positionY * scale, mapObject.positionZ * scale);
							iCIt->rotations.push_back (QuaternionFromAxisAngle(Vector3{ 0.0F, 0.0F, 1.0F }, mapObject.rotationZ));
							iCIt->scales.emplace_back (scale, scale, scale);
						}
						else {
							m_scene.instances.push_back (InstanceCollection {
								.mesh = raylibMeshResource.mesh,
								.texture = raylibTextureResource.texture,
								.material = R3D_GetDefaultMaterial (),
								.positions = { Vector3 {static_cast<float>(mapObject.positionX * scale), static_cast<float>(mapObject.positionY * scale), static_cast<float>(mapObject.positionZ * scale)} },
								.rotations = { QuaternionFromAxisAngle(Vector3{ 0.0F, 0.0F, 1.0F }, mapObject.rotationZ) },
								.scales = { Vector3 {scale, scale, scale} }
							});
							m_scene.instances.back ().material.albedo.texture = * m_scene.instances.back ().texture;
						}

						for (const PropMetaData::Mesh::Collider::TriangleCollider & triangleCollider : collider.triangleColliders) {
							sceneMesh.triangleColliders.push_back ({
								.v1 = Vector3Transform (Vector3 { .x = triangleCollider.v1.x, .y = triangleCollider.v1.y, .z = triangleCollider.v1.z }, transform),
								.v2 = Vector3Transform (Vector3 { .x = triangleCollider.v2.x, .y = triangleCollider.v2.y, .z = triangleCollider.v2.z }, transform),
								.v3 = Vector3Transform (Vector3 { .x = triangleCollider.v3.x, .y = triangleCollider.v3.y, .z = triangleCollider.v3.z }, transform),
							});
						}

						for (const PropMetaData::Mesh::Collider::RectCollider & rectCollider : collider.rectColliders) {
							sceneMesh.rectColliders.push_back ({
								.v1 = Vector3Transform (Vector3 { .x = rectCollider.v1.x, .y = rectCollider.v1.y, .z = rectCollider.v1.z }, transform),
								.v2 = Vector3Transform (Vector3 { .x = rectCollider.v2.x, .y = rectCollider.v2.y, .z = rectCollider.v2.z }, transform),
								.v3 = Vector3Transform (Vector3 { .x = rectCollider.v3.x, .y = rectCollider.v3.y, .z = rectCollider.v3.z }, transform),
								.v4 = Vector3Transform (Vector3 { .x = rectCollider.v4.x, .y = rectCollider.v4.y, .z = rectCollider.v4.z }, transform),
							});
						}

						for (const PropMetaData::Mesh::Collider::BoxCollider & boxCollider : collider.boxColliders) {
							Vector3 v1 = Vector3Transform (Vector3 { .x = boxCollider.vMin.x, .y = boxCollider.vMin.y, .z = boxCollider.vMin.z }, transform);
							Vector3 v2 = Vector3Transform (Vector3 { .x = boxCollider.vMax.x, .y = boxCollider.vMax.y, .z = boxCollider.vMax.z }, transform);
							Vector3 vMin, vMax;

							if (v1.x < v2.x) {
								vMin.x = v1.x;
								vMax.x = v2.x;
							}
							else {
								vMin.x = v2.x;
								vMax.x = v1.x;
							}

							if (v1.y < v2.y) {
								vMin.y = v1.y;
								vMax.y = v2.y;
							}
							else {
								vMin.y = v2.y;
								vMax.y = v1.y;
							}

							if (v1.z < v2.z) {
								vMin.z = v1.z;
								vMax.z = v2.z;
							}
							else {
								vMin.z = v2.z;
								vMax.z = v1.z;
							}

							sceneMesh.boxColliders.push_back ({
								// NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers)
								.position = Vector3Scale (Vector3Add (vMin, vMax), 0.5F),
								.size = Vector3Subtract (vMax, vMin),
							});
						}

						m_sceneObjects.meshes.push_back (std::move (sceneMesh));
					}
				}
				else if (true == group.sprites.contains (propName)) {
					std::string textureFile = library.getActualTextureFileName (group.sprites.at (propName).diffuseFile);
					const GPUResourceManager::TextureResource & raylibTextureResource = raylibTextureResources.at (libraryName).at (textureFile);
					const GPUResourceManager::SpriteResource & raylibSpriteResource = raylibSpriteResources.at (libraryName).at (textureFile);

					for (const Map::MapObject & mapObject : propInfo) {
						const Matrix transform = MatrixMultiply (
							MatrixTranslate (
								static_cast <float> (mapObject.positionX),
								static_cast <float> (mapObject.positionY),
								static_cast <float> (mapObject.positionZ)
							),
							MatrixScale (scale, scale, scale)
						);

						SceneSprite sceneSprite = {
							.transform = transform,
							.mesh = raylibSpriteResource.mesh,
							.texture = raylibTextureResource.texture,
							.material = R3D_GetDefaultMaterial (),
						};
						sceneSprite.material.albedo.texture = * sceneSprite.texture;
						sceneSprite.material.billboardMode = R3D_BILLBOARD_FRONT;
						m_sceneObjects.sprites.push_back (std::move (sceneSprite));
					}
				}
			}
		}
	}

	std::cout << "I: " << m_scene.instances.size () << '\n';

	for (InstanceCollection& col : m_scene.instances)
	{
		std::cout << '\t' << col.positions.size () << '\n';
		const int n = static_cast<int>(col.positions.size());
		assert(n > 0);
		assert(col.positions.size() == col.rotations.size());
		assert(col.positions.size() == col.scales.size());

		col.buffer = R3D_LoadInstanceBuffer (n, kFlags);

		Vector3*    p = static_cast<Vector3*>(
			R3D_MapInstances(col.buffer, R3D_INSTANCE_POSITION, false));
		Quaternion* r = static_cast<Quaternion*>(
			R3D_MapInstances(col.buffer, R3D_INSTANCE_ROTATION, false));
		Vector3*    s = static_cast<Vector3*>(
			R3D_MapInstances(col.buffer, R3D_INSTANCE_SCALE, false));

		if (p == nullptr || r == nullptr || s == nullptr) {
			throw std::runtime_error ("E");
		}

		std::copy(col.positions.begin(), col.positions.end(), p);
		std::copy(col.rotations.begin(), col.rotations.end(), r);
		std::copy(col.scales.begin(),    col.scales.end(),    s);

		R3D_UnmapInstances(col.buffer, kFlags);
	}
}

void MapRendererR3DBackend::render (Camera & camera) {
# if 1
	for (const auto& col : m_scene.instances) {
		const int n = static_cast<int>(col.positions.size());

		R3D_DrawMeshInstanced(*col.mesh, col.material, col.buffer, n);
	}
# else
	for (const SceneMesh & mesh : m_sceneObjects.meshes) {
		R3D_DrawMeshPro (* mesh.mesh, mesh.material, mesh.transform);
	}
# endif
	//
	// for (const SceneSprite & sprite : m_sceneObjects.sprites) {
	// 	R3D_DrawMeshPro (* sprite.mesh, sprite.material, sprite.transform);
	// 	// DrawBillboardPro (
	// 	// 	camera,
	// 	// 	* sprite.texture,
	// 	// 	sprite.rect,
	// 	// 	sprite.position,
	// 	// 	{ .x = 0, .y = 0, .z = 1 },
	// 	// 	sprite.size,
	// 	// 	sprite.origin,
	// 	// 	0,
	// 	// 	sprite.tint
	// 	// );
	// }
}

void MapRendererR3DBackend::renderCollisionGeometry (bool wireframe) {
	for (const SceneMesh & mesh : m_sceneObjects.meshes) {
		for (const SceneTriangleCollider & collider : mesh.triangleColliders) {
			DrawTriangle3D (collider.v1, collider.v2, collider.v3, m_collisionGeometryFaceColor);
			DrawTriangle3D (collider.v1, collider.v3, collider.v2, m_collisionGeometryFaceColor);

			if (true == wireframe) {
				DrawLine3D (collider.v1, collider.v2, m_collisionGeometryEdgeColor);
				DrawLine3D (collider.v2, collider.v3, m_collisionGeometryEdgeColor);
				DrawLine3D (collider.v3, collider.v1, m_collisionGeometryEdgeColor);
			}
		}

		for (const SceneRectCollider & collider : mesh.rectColliders) {
			DrawTriangle3D (collider.v1, collider.v2, collider.v3, m_collisionGeometryFaceColor);
			DrawTriangle3D (collider.v1, collider.v3, collider.v2, m_collisionGeometryFaceColor);

			DrawTriangle3D (collider.v2, collider.v3, collider.v4, m_collisionGeometryFaceColor);
			DrawTriangle3D (collider.v2, collider.v4, collider.v3, m_collisionGeometryFaceColor);

			if (true == wireframe) {
				DrawLine3D (collider.v1, collider.v2, m_collisionGeometryEdgeColor);
				DrawLine3D (collider.v2, collider.v4, m_collisionGeometryEdgeColor);
				DrawLine3D (collider.v4, collider.v3, m_collisionGeometryEdgeColor);
				DrawLine3D (collider.v3, collider.v1, m_collisionGeometryEdgeColor);
			}
		}

		for (const SceneBoxCollider & collider : mesh.boxColliders) {
			DrawCubeV (collider.position, collider.size, m_collisionGeometryFaceColor);

			if (true == wireframe) {
				DrawCubeWiresV (collider.position, collider.size, m_collisionGeometryEdgeColor);
			}
		}
	}
}

// cppcheck-suppress shadowFunction
void MapRendererR3DBackend::setResourceManager (std::shared_ptr <GPUResourceManager> resourceManager) {
	m_gpuResourceManager = std::move (resourceManager);
}

std::shared_ptr <MapRendererR3DBackend::GPUResourceManager> MapRendererR3DBackend::resourceManager () const {
	return m_gpuResourceManager;
}

// cppcheck-suppress shadowFunction
void MapRendererR3DBackend::setMap (std::shared_ptr <Map> map) {
	m_map = std::move (map);
}

std::shared_ptr <Map> MapRendererR3DBackend::map () const {
	return m_map;
}

void MapRendererR3DBackend::setCollisionGeometryFaceColor (Color color) {
	m_collisionGeometryFaceColor = color;
}

void MapRendererR3DBackend::setCollisionGeometryEdgeColor (Color color) {
	m_collisionGeometryEdgeColor = color;
}

Color MapRendererR3DBackend::collisionGeometryFaceColor () const {
	return m_collisionGeometryFaceColor;
}

Color MapRendererR3DBackend::collisionGeometryEdgeColor () const {
	return m_collisionGeometryEdgeColor;
}
