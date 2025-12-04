package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Application.ApplicationType
import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Input
import com.badlogic.gdx.math.Vector2


class InputHandler(val game: Main) {
    private val platform: ApplicationType = Gdx.app.type


    // Get direction input
    fun GetInputDirection() : Vector2 {
        var tempVector: Vector2 = Vector2(0f, 0f)

        if (platform == ApplicationType.Desktop) { // For Windows inputs
            val wKeyPressed: Boolean = Gdx.input.isKeyPressed(Input.Keys.W)
            val aKeyPressed: Boolean = Gdx.input.isKeyPressed(Input.Keys.A)
            val sKeyPressed: Boolean = Gdx.input.isKeyPressed(Input.Keys.S)
            val dKeyPressed: Boolean = Gdx.input.isKeyPressed(Input.Keys.D)


            // Count how many key pressed
            var keyPressed: Int = 0
            if (wKeyPressed) keyPressed++
            if (aKeyPressed) keyPressed++
            if (sKeyPressed) keyPressed++
            if (dKeyPressed) keyPressed++


            if ((keyPressed == 0) or (keyPressed == 4)) { // No input or meaningless input

            } else if (keyPressed == 1) { // For only one keyboard input
                if (wKeyPressed) {
                    tempVector.y++
                } else if (aKeyPressed) {
                    tempVector.x--
                } else if (sKeyPressed) {
                    tempVector.y--
                } else if (dKeyPressed) {
                    tempVector.x++
                }
            } else { // For two or three inputs
                if (wKeyPressed) {
                    if (sKeyPressed) { // w and s cancelled , check if the third key
                        if (aKeyPressed) tempVector.x--
                        if (dKeyPressed) tempVector.x++
                    } else { // s not pressed , check a and d
                        if (aKeyPressed && dKeyPressed) { // a and d cancelled
                            tempVector.y++
                        } else { // only w and a or d
                            if (aKeyPressed) tempVector = Vector2(-0.71f, 0.71f)
                            if (dKeyPressed) tempVector = Vector2(0.71f, 0.71f)
                        }
                    }
                } else if (aKeyPressed) { // w not pressed
                    if (dKeyPressed) { // a and d cancelled , check if s pressed
                        if (sKeyPressed) tempVector.y--
                    } else if (sKeyPressed) tempVector = Vector2(-0.71f, -0.71f)
                } else tempVector = Vector2(0.71f, -0.71f) // only s and d pressed left
            }
        } else if (platform == ApplicationType.Android) { // For Android input
            if (game.touchpad.isTouched) {
                tempVector = Vector2(game.touchpad.knobPercentX, game.touchpad.knobPercentY)
            }
        }
        return tempVector
    }

    // Get interaction input
    fun GetInteraction() : Boolean {
        if (platform == ApplicationType.Desktop) { // For Windows input
            return Gdx.input.isKeyPressed(Input.Keys.F)
        } else if (platform == ApplicationType.Android) { // For Android input
            return game.interactButton.isPressed
        }
        return false
    }

    // Get skill input
    fun GetSkill() : Boolean {
        if (platform == ApplicationType.Desktop) { // For Windows input
            return Gdx.input.isKeyPressed(Input.Keys.E)
        } else if (platform == ApplicationType.Android) { // For Android input
            return game.skillButton.isPressed
        }
        return false
    }

    // Get settings input
    fun GetSettings() : Boolean {
        if (platform == ApplicationType.Desktop) { // For Windows input
            return Gdx.input.isKeyPressed(Input.Keys.ESCAPE)
        } else if (platform == ApplicationType.Android) { // For Android input
            return game.settingsButton.isPressed
        }
        return false
    }
}
