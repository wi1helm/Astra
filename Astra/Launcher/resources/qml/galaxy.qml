import QtQuick
import QtQuick3D
import QtQuick3D.Helpers
import Galaxy 1.0

Item {
    id: root
    anchors.fill: parent

    // Camera Controller
    QtObject {
        id: controller
        objectName: "camController"

        property vector3d origin: Qt.vector3d(0,0,0)
        property real radius: 500
        property real yaw: 0
        property real pitch: 0

        // Orbit animation state
        property vector3d orbitFromOrigin: Qt.vector3d(0,0,0)
        property real     orbitFromRadius: 500
        property vector3d orbitToOrigin:   Qt.vector3d(0,0,0)
        property real     orbitToRadius:   500
        property real     orbitT:          1.0
        // Pov controller propert
        property bool     povMode:         false
        property real     fov:             60
        property int      povStarIndex:    -1

        NumberAnimation on orbitT {
            id: orbitAnim
            from: 0.0; to: 1.0
            duration: 600
            easing.type: Easing.InOutCubic
            running: false
        }

        function apply() {
            let yr = yaw   * Math.PI / 180
            let pr = pitch * Math.PI / 180
            camera.fieldOfView = fov

            if(!povMode){
                radius = Math.max(1, radius)

                camera.position = Qt.vector3d(
                    origin.x + radius * Math.cos(pr) * Math.sin(yr),
                    origin.y + radius * Math.sin(pr),
                    origin.z + radius * Math.cos(pr) * Math.cos(yr)
                )
            }
            else{
                radius = 0.0
                camera.position = Qt.vector3d(
                    origin.x + fov * Math.cos(pr) * Math.sin(yr),
                    origin.y + fov * Math.sin(pr),
                    origin.z + fov * Math.cos(pr) * Math.cos(yr)
                )
            }

            camera.lookAt(origin)
        }

        // Smoothly fly to a new star — origin and radius animate together
        function setOrbit(o, r) {
            exitPovMode()
            orbitFromOrigin = origin
            orbitFromRadius = radius
            orbitToOrigin   = o
            orbitToRadius   = r
            orbitT = 0.0
            orbitAnim.restart()
        }

        // Jump to a full camera state instantly (e.g. loading a saved view)
        function setState(o, r, y, p) {
            orbitAnim.stop()
            origin = o
            radius = r
            yaw    = y
            pitch  = p
            apply()
        }

        // Expose radius setter for C++ zoom resets if needed
        function setRadius(r) {
            radius = r
            apply()
        }

        // Function used for when user is in star pov
        function setFov(f){
            fov = f
            apply()
        }

        function exitPovMode(){
            povMode = false
            fov = 60
            povStarIndex = -1
            apply()
        }

        function enterPovMode(){
            povMode = true
            apply()
        }

        onOrbitTChanged: {
            let t = orbitT
            origin = Qt.vector3d(
                orbitFromOrigin.x + (orbitToOrigin.x - orbitFromOrigin.x) * t,
                orbitFromOrigin.y + (orbitToOrigin.y - orbitFromOrigin.y) * t,
                orbitFromOrigin.z + (orbitToOrigin.z - orbitFromOrigin.z) * t
            )
            radius = orbitFromRadius + (orbitToRadius - orbitFromRadius) * t
            apply()
        }

        onYawChanged:   apply()
        onPitchChanged: apply()
    }
    /*
    // Highliter
    QtObject {
        id: highliter
        objectName: "highliter"

        // ToDO fixa detta. gör typ en showHighlite och hideHighlight methoder som sen körs från cpp.
        function pickStar(x, y, onDoubleClick = false) {
            var result = galaxy.pick(x, y);
            if (!result.objectHit) return;
            var instancer  = result.objectHit.starInstancer;
            var idx        = result.instanceIndex;
            var pos        = bridge.getStarPosition(instancer, idx);

            if (highlight.visible && highlight.position === pos) {
                hideHighlight();
            } else {
                triggerHighlight(instancer, idx);
            }
            if (onDoubleClick) moveToStar(result.objectHit.starInstancer, result.instanceIndex);
            else bridge.onStarClick(result.objectHit.starInstancer, result.instanceIndex);
        }

        function triggerHighlight(instancer, instancerIndex) {
            var pos = bridge.getStarPosition(instancer,instancerIndex)
            console.log("Pos: " + highlightedStar + " Hightlight vis: " + highlight.visible);
            if (!pos) return;
            highlight.x = pos.x;
            highlight.y = pos.y;
            highlight.z = pos.z;
            highlight.position = Qt.vector3d(pos.x, pos.y, pos.z);
            highlight.visible = true
        }

        function hideHighlight() {
            highlight.visible = false
        }
    }

    */

    // 3D View
    View3D {
        id: view
        anchors.fill: parent

        environment: ExtendedSceneEnvironment {
            clearColor: "black"
            backgroundMode: SceneEnvironment.Color
            tonemapMode: SceneEnvironment.TonemapModeAces
            // Glow
            glowEnabled: true
            glowStrength: 0.6
            glowIntensity: 0.85
            glowBloom: 1.5
            glowBlendMode: ExtendedSceneEnvironment.GlowBlendMode.Additive
            glowLevel: ExtendedSceneEnvironment.GlowLevel.One |
                       ExtendedSceneEnvironment.GlowLevel.Two |
                       ExtendedSceneEnvironment.GlowLevel.Three
            glowHDRMaximumValue: 8.0
            // Flare
            lensFlareEnabled: true
            lensFlareApplyStarburstTexture: true
            lensFlareBloomScale: 0.02
            lensFlareBlurAmount: 2
            lensFlareDistortion: 20
            lensFlareGhostDispersal: 0.5
        }

        PerspectiveCamera {
            id: camera
            position: Qt.vector3d(0, 0, 1000)
            clipFar: 1e7
            clipNear: 150
        }

        DirectionalLight {
            eulerRotation: Qt.vector3d(-30, 0, 0)
            brightness: 2.0
            color: "white"
        }

        Model {
            source: "#Sphere"
            instancing: instancer
            pickable: true

            materials: [
                CustomMaterial {
                    shadingMode: CustomMaterial.Unshaded
                    vertexShader: "star.vert"
                    fragmentShader: "star.frag"
                    property TextureInput spriteSheet: TextureInput {
                        texture: Texture {
                            source: "qrc:/textures/star/star_sprite_sheet.png"
                        }
                    }
                }
            ]
        }
    }

    // Input
    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        hoverEnabled: true

        property int lastX: 0
        property int lastY: 0

        // click = select star
        onClicked: (mouse) => {
            if (mouse.button !== Qt.LeftButton) return

            const result = view.pick(mouse.x, mouse.y)
            if (!result.objectHit) return

            if (controller.povMode && result.instanceIndex === controller.povStarIndex) return

            galaxy.onStarClicked(result.instanceIndex)
        }

        // double click = navigate / move camera
        onDoubleClicked: (mouse) => {
            if (mouse.button !== Qt.LeftButton) return

            const result = view.pick(mouse.x, mouse.y)
            if (!result.objectHit) return

            controller.povStarIndex = result.instanceIndex
            galaxy.onStarDoubleClicked(result.instanceIndex)
        }

        // start drag
        onPressed: (mouse) => {
            if (mouse.button === Qt.RightButton) {
                lastX = mouse.x
                lastY = mouse.y
            }
        }

        // orbit camera
        property real pixelsPerFullRotation: 1000
        property real pixelsPerPitchRotation: 1000
        onPositionChanged: (mouse) => {
            if (!(mouse.buttons & Qt.RightButton)) return

            let dx = mouse.x - lastX
            let dy = mouse.y - lastY

            controller.yaw   += (dx / pixelsPerFullRotation) * 360 * controller.fov / 60.0
            controller.pitch += (dy / pixelsPerPitchRotation) * 360 * controller.fov / 60.0

            controller.pitch = Math.max(-89, Math.min(89, controller.pitch))

            lastX = mouse.x
            lastY = mouse.y
        }

        // zoom
        onWheel: (wheel) => {
            if (!controller.povMode){
                galaxy.updateZoom(wheel.angleDelta.y)
            }
            else{
                controller.setFov(Math.max(10, Math.min(120, controller.fov - wheel.angleDelta.y / 10)))
            }

        }
    }

    Component.onCompleted: controller.apply()
}
