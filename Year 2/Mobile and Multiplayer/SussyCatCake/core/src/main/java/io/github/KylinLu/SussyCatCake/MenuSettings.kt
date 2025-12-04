package io.github.KylinLu.SussyCatCake;

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.scenes.scene2d.Stage
import com.badlogic.gdx.scenes.scene2d.ui.Label
import com.badlogic.gdx.scenes.scene2d.ui.Slider
import com.badlogic.gdx.scenes.scene2d.ui.Table
import com.badlogic.gdx.scenes.scene2d.ui.TextButton
import com.badlogic.gdx.scenes.scene2d.ui.Window
import com.badlogic.gdx.utils.Null
import com.badlogic.gdx.utils.ScreenUtils
import com.badlogic.gdx.utils.viewport.ScreenViewport
import com.kotcrab.vis.ui.widget.Menu
import ktx.actors.onClickEvent
import ktx.scene2d.textTooltip

class MenuSettings(private val game: Main) : Window("Settings", game.skin) {
    private val volumeLabel = Label("Volume : ", game.skin)
    private val volumeSlider = Slider(0f, 1f, 0.05f, false, game.skin)
    private val saveButton = TextButton("Save Settings", game.skin)
    private var backButton = TextButton("Back", game.skin)
    private val table = Table()

    var menuMain: MenuMain? = null
    var gameLobby: GameLobby? = null
    var gameMain: GameMain? = null

    private var tempVolume = game.volume


    init {
        isMovable = false // No drag
        isResizable = false // No resize

        setPosition((Gdx.graphics.width - width) / 2 - 280, (Gdx.graphics.height - height) / 2)

        volumeSlider.value = tempVolume

        table.add(volumeLabel).width(200f).height(80f).center()
        table.add(volumeSlider).width(500f).height(80f).padBottom(10f).row()
        table.add(saveButton).width(200f).height(60f).center()
        table.add(backButton).width(200f).height(60f).center()

        add(table)

        volumeSlider.addListener { tempVolume = volumeSlider.value; true }

        saveButton.onClickEvent { event ->
            // apply volume and store to prefs
            game.volume = tempVolume
            game.prefs.putFloat("volume", tempVolume)
            game.prefs.flush()
        }
        backButton.onClickEvent { event ->
            if (gameMain != null) {
                //gameMain
            } else if (gameLobby != null) {
                //gameLobby
            } else {
                menuMain?.enableButtons()
            }
            this@MenuSettings.remove() // remove from scene
        }

        pack()
    }

}
