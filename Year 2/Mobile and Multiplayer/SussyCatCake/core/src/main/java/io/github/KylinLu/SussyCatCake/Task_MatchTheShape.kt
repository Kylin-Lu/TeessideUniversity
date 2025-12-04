package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.Sprite
import com.badlogic.gdx.scenes.scene2d.InputEvent
import com.badlogic.gdx.scenes.scene2d.InputListener
import com.badlogic.gdx.scenes.scene2d.Touchable
import com.badlogic.gdx.scenes.scene2d.ui.Image
import com.badlogic.gdx.scenes.scene2d.ui.Window
import com.badlogic.gdx.scenes.scene2d.utils.SpriteDrawable
import com.badlogic.gdx.utils.Timer

class Task_MatchTheShape(private val game: Main, private val gameMain: GameMain) : Window("Match The Shapes", game.skin) {
    private val taskBackground = Sprite(Texture("task/MatchTheShape/Background.png"))
    private val draggablePatterns = mutableListOf<Image>()  // draggable patterns
    private var draggedPattern: Image? = null  // current patterns


    init {
        isMovable = false // No drag
        isResizable = false // No resize
        isModal = true
        touchable = Touchable.enabled
        setSize(768f, 448f)
        setPosition((Gdx.graphics.width - width) / 2, (Gdx.graphics.height - height) / 2)

        // add images to list
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Arch.png", "Arch"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Cylinder.png", "Cylinder"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Rectangle.png", "Rectangle"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Semi_Circle.png", "Semi_Circle"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Square.png", "Square"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Thin_Rectangle.png", "Thin_Rectangle"))
        draggablePatterns.add(createDraggablePattern("task/MatchTheShape/Triangle.png", "Triangle"))

        // location
        taskBackground.setSize(768f, 448f)
        background = SpriteDrawable(taskBackground)

        for (pattern in draggablePatterns) {
            pattern.setPosition(100f*draggablePatterns.indexOf(pattern)-100, -200f)
            add(pattern)
        }

        pack()
    }

    private fun createDraggablePattern(texturePath: String, newName: String): Image {
        return Image(Texture(texturePath)).apply {
            setName(newName); setScale(2.0f)
            addListener(createDragListener(this))}
    }

    private fun createDragListener(pattern: Image): InputListener {
        return object : InputListener() {
            private var startX = 0f
            private var startY = 0f

            override fun touchDown(event: InputEvent?, x: Float, y: Float, pointer: Int, button: Int): Boolean {
                startX = x
                startY = y
                pattern.toFront()
                draggedPattern = pattern
                return true
            }

            override fun touchDragged(event: InputEvent?, x: Float, y: Float, pointer: Int) {
                pattern.moveBy(x - startX, y - startY)
            }

            override fun touchUp(event: InputEvent?, x: Float, y: Float, pointer: Int, button: Int) {
                Gdx.app.log("Shape", pattern.x.toString() + " " + pattern.y.toString())
                if (checkMatch(pattern)) {
                    pattern.isVisible = false
                    draggablePatterns.remove(pattern)
                    pattern.clear()
                    if (draggablePatterns == emptyList<Image>()) {
                        // remove windows after 2s
                        Timer.schedule(object : Timer.Task() {
                            override fun run() {
                                game.stage.root.touchable = Touchable.enabled
                                game.NET.taskFinish()
                                this@Task_MatchTheShape.remove() // remove from scene
                            }
                        }, 2f)
                    }
                }
                draggedPattern = null
            }
        }
    }

    private fun checkMatch(pattern: Image): Boolean {
        if (game.MATHS.getDistance(pattern.x, pattern.y, 128.0f, 280.0f) <= 50) return true
        when (pattern.name) { // check after square
            "Arch" -> if (game.MATHS.getDistance(pattern.x, pattern.y, 550.0f, 270.0f) <= 50) return true
            "Cylinder" -> if (game.MATHS.getDistance(pattern.x, pattern.y, 16.0f, 270.0f) <= 50) return true
            "Semi_Circle" -> if (game.MATHS.getDistance(pattern.x, pattern.y, 440.0f, 270.0f) <= 50) return true
            "Thin_Rectangle" -> if (game.MATHS.getDistance(pattern.x, pattern.y, 250.0f, 240.0f) <= 50) return true
            "Triangle" -> if (game.MATHS.getDistance(pattern.x, pattern.y, 340.0f, 280.0f) <= 50) return true
            else -> return false
        }; return false // not at position
    }
}
