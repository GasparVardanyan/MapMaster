## TODOs
- [ ] fix the smart ptr vs reference mess
- [ ] resource overlap behaviour
- [x] better camera controller
- [ ] parse occluders
- [x] R3D backend for PropGPUResourceManager
- [x] R3D map rendering - half done
- [ ] imgui docking and rlImgui
- [ ] 3d backend cmake toggles
- [ ] helper cpu resource backend for utils
- [ ] divide MapRenderer to two classes: scene and scenerenderer
- [ ] instanced rendering
- [ ] SharedResourceManager based sprite and collision primitive management
- [ ] Enhanced collision primitive data representation
- [ ] GPUResourceManagerViewer with imgui docking and rlImgui

## BUGs
- [x] CPU resource manager makes use of loaded mesh and texture resources after
processing them and so prevents the use of non collecting ParallelTask

## TEST
- [x] Map renderer must stay valid after dropping the resource manager
