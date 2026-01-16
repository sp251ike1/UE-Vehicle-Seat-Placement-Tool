# Vehicle Seat Authoring Tool (Experimental)

An Unreal Engine Editor Plugin designed to provide a visual workflow for placing seat transforms on vehicle meshes. 

This project was a deep dive into **Tools Programming** and **Editor-side C++**, focusing on extending the Unreal Engine interface to improve designer workflows.

## 📺 Project Showcase
[**Click here to watch the Tool in Action (YouTube)**](https://www.youtube.com/watch?v=5Hmy9w8HIvU)

> **Note:** This is an experimental prototype. While the core viewport interaction and gizmo logic are functional, the data serialization (baking to Data Assets) remains a work-in-progress.

## 🛠 Technical Implementation

This tool bypasses standard UMG/Runtime logic to interface directly with the Unreal Editor’s low-level systems.

### Key Features Accomplished:
* **Custom Asset Editor:** Implemented using `FAssetEditorToolkit`, standing up a standalone, dedicated window for vehicle configuration.
* **Custom Editor Viewport:** Built a functional viewport using `FEditorViewportClient` to render the vehicle and seat proxies independently of the main level editor.
* **Gizmo & Interaction:** Successfully integrated the engine's 3D transformation gizmos. Users can select, move, and rotate seat proxies in 3D space.
* **Advanced Selection:** Implemented `HHitProxy` logic, allowing for accurate mouse-click selection of 3D objects within the custom viewport.
* **Slate UI:** Developed a custom Details Panel and toolbar buttons using the Slate UI framework.
