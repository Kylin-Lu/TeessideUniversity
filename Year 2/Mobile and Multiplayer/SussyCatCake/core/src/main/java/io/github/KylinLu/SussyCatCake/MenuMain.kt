package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Screen
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.scenes.scene2d.Touchable
import com.badlogic.gdx.scenes.scene2d.ui.TextButton
import com.badlogic.gdx.scenes.scene2d.ui.TextField
import com.badlogic.gdx.utils.ScreenUtils
import ktx.actors.onClickEvent
import java.nio.ByteBuffer


class MenuMain(private val game: Main) : Screen {
    private val joinButton = TextButton("Join Game", game.skin)
    private val createButton = TextButton("Create Lobby", game.skin)
    private val settingsButton = TextButton("Settings", game.skin)
    private val exitButton = TextButton("Exit Game", game.skin)
    private val nameField = TextField(game.name, game.skin)
    private lateinit var menuLobby: MenuLobby

    init {
        game.settingsWindow.menuMain = this  // assign MenuMain of MenuSettings
        game.stage.clear()

        // init of buttons
        joinButton.setSize(200f, 60f)
        joinButton.setPosition(100f, 200f)
        createButton.setSize(200f, 60f)
        createButton.setPosition(400f, 200f)
        settingsButton.setSize(200f, 60f)
        settingsButton.setPosition(700f, 200f)
        exitButton.setSize(200f, 60f)
        exitButton.setPosition(1000f, 200f)
        nameField.setPosition(500f, 500f)
        nameField.text = game.name

        // add buttons to stage
        game.stage.addActor(joinButton)
        game.stage.addActor(createButton)
        game.stage.addActor(settingsButton)
        game.stage.addActor(exitButton)
        game.stage.addActor(nameField)

        // set input
        Gdx.input.inputProcessor = game.stage

        // button events
        joinButton.onClickEvent { event ->
            if (nameField.text == "None") { // check name
                println("Name is empty")
            } else {
                // store name to prefs
                name = nameField.text
                game.prefs.putString("name", name)
                game.prefs.flush()

                // player info
                game.self.setName(name)
                game.players.add(game.self)
                menuLobby = MenuLobby(game, this@MenuMain)  // init MenuLobby

                if (game.onlineMode) {
                    game.NET.start()
                    game.NET.requestServer(game.self.encode())
                    disableButtons() // disable all buttons
                    game.stage.addActor(menuLobby) // show MenuLobby windows
                } else {
                    Gdx.app.log("Net", "Now is offline mode , please change to online")
                }
            }
        }
        createButton.onClickEvent { event ->
            if (nameField.text == "None") { // check name
                println("Name is empty")
            } else {
                // store name to prefs
                name = nameField.text
                game.prefs.putString("name", name)
                game.prefs.flush()

                // player info
                game.self.setName(name)
                game.players.add(game.self)

                if (game.onlineMode) { game.NET.start() ; game.NET.createServer() }

                // set screen to Game Lobby
                game.screen = GameLobby(game)
                dispose()
            }
        }
        settingsButton.onClickEvent { event ->
            disableButtons() // disable all buttons
            game.stage.addActor(game.settingsWindow) // show setting windows
        }
        exitButton.onClickEvent { event ->
            // store name to prefs
            name = nameField.text
            game.prefs.putString("name", name)
            game.prefs.flush()
            Gdx.app.exit() // exit
        }
    }


    override fun render(delta: Float) {
        ScreenUtils.clear(Color.BLACK)

        game.viewport.apply()
        game.batch.projectionMatrix = game.viewport.camera.combined

        game.stage.act(delta)
        game.stage.draw()
    }

    override fun resize(width: Int, height: Int) {
        game.viewport.update(width, height, true)
    }

    override fun pause() {
        //
    }

    override fun resume() {
        //
    }

    override fun show() {
        //
    }

    override fun hide() {
        //
    }

    override fun dispose() {
        //
    }

    fun disableButtons() {
        joinButton.touchable = Touchable.disabled
        createButton.touchable = Touchable.disabled
        settingsButton.touchable = Touchable.disabled
        exitButton.touchable = Touchable.disabled
    }

    fun enableButtons() {
        joinButton.touchable = Touchable.enabled
        createButton.touchable = Touchable.enabled
        settingsButton.touchable = Touchable.enabled
        exitButton.touchable = Touchable.enabled
    }
}
