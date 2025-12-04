package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.scenes.scene2d.Touchable
import com.badlogic.gdx.scenes.scene2d.ui.Label
import com.badlogic.gdx.scenes.scene2d.ui.TextButton
import com.badlogic.gdx.scenes.scene2d.ui.Window
import com.badlogic.gdx.utils.Timer
import ktx.actors.onClickEvent
import java.util.Random


class Task_PressTheButtons(private val game: Main, private val gameMain: GameMain) : Window("Press The Buttons", game.skin) {
    private val buttonCount = 8
    private val clickedButtons = mutableSetOf<TextButton>()
    private val random = Random()

    init {
        isMovable = false // No drag
        isResizable = false // No resize
        isModal = true
        touchable = Touchable.enabled
        setSize(800f, 500f)
        setPosition((Gdx.graphics.width - width) / 2, (Gdx.graphics.height - height) / 2)
        defaults().pad(10f)

        // buttons
        val buttonSize = 80f
        repeat(buttonCount) {
            val button = TextButton("${it + 1}", game.skin)
            button.setSize(buttonSize, buttonSize)
            button.setPosition(
                random.nextFloat() * (width - buttonSize),
                random.nextFloat() * (height - buttonSize)
            )
            button.onClickEvent { event ->
                if (button !in clickedButtons) { // first time click
                    button.color = Color.GREEN
                    clickedButtons.add(button)

                    if (clickedButtons.size == buttonCount) { // task completed
                        val label = Label("Task Complete", game.skin)
                        label.setPosition(width / 2 - width / 6, height / 2)
                        addActor(label)

                        // remove windows after 2s
                        Timer.schedule(object : Timer.Task() {
                            override fun run() {
                                game.stage.root.touchable = Touchable.enabled
                                game.NET.taskFinish()
                                this@Task_PressTheButtons.remove() // remove from scene
                            }
                        }, 2f)
                    }
                }
            }
            addActor(button)
        }
    }
}
