package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Screen
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.maps.tiled.TiledMap
import com.badlogic.gdx.maps.tiled.TiledMapTileLayer
import com.badlogic.gdx.maps.tiled.TmxMapLoader
import com.badlogic.gdx.maps.tiled.renderers.OrthogonalTiledMapRenderer
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.scenes.scene2d.ui.TextButton
import com.badlogic.gdx.utils.ScreenUtils
import ktx.actors.onClickEvent
import ktx.math.plus
import ktx.math.times
import ktx.tiled.layer
import java.nio.ByteBuffer


class GameLobby(private val game: Main) : Screen {
    // init of tiled map
    private val map: TiledMap = TmxMapLoader().load("maps/mapLobby.tmx")
    private val layerWall: TiledMapTileLayer = map.layer("Wall") as TiledMapTileLayer

    // base data
    private val speed: Float = 4f
    private var delta: Float = -1f
    private var movement: Vector2 = Vector2(0f, 0f)
    private var tempLocation: Vector2 = Vector2(0f, 0f)

    // exit server button
    private val exitButton = TextButton("Exit Server", game.skin)


    init {
        game.settingsWindow.gameLobby = this // assign GameMain of MenuSettings
        game.stage.clear() // clear the stage
        game.inGame = true

        // check if android and launch touchpad and buttons
        if (game.android) { // init of touchpad if android
            Gdx.app.log("Game", "Touchpad launched") // check if android
            game.enableTouchpad()
            game.enableButtons()
        }

        // player and camera
        game.self.update(27f, 32f, Actions.NONE)

        // map and collision
        game.tiledMapRenderer = OrthogonalTiledMapRenderer(map, (1/game.tileSize))

        layerWall.let { layer ->
            for (x in 0 until 64) {
                for (y in 0 until 64) {
                    if (layer.getCell(x, y) != null) game.collisionTiles[x][y] = true
                }
            }
        }

        // exit button
        exitButton.onClickEvent { event->
            if (game.onlineMode) { game.NET.leaveServer() }
            game.inGame = false

            // set screen to Menu Main
            game.screen = MenuMain(game)
            dispose()
        }
        game.stage.addActor(exitButton)

        // set input
        Gdx.input.inputProcessor = game.stage
    }

    private fun PlayerInputs() {
        delta = Gdx.graphics.deltaTime                  // get delta time

        // player input part
        movement = game.INPUT.GetInputDirection()       // get direction
        val action = if (game.INPUT.GetInteraction()) { Actions.INTERACT }  // get action
                     else if (game.INPUT.GetSkill()) { Actions.SKILL } else { Actions.NONE }

        game.self.update(action)

        if (game.INPUT.GetSettings()) {
            game.stage.addActor(game.settingsWindow)
        }
    }

    private fun GameLogic() {
        // collision check
        movement = movement * speed * delta                 // calculate movement distance
        tempLocation = game.self.getLocation() + movement   // calculate location after moving
        if ((tempLocation.x < 0) or (tempLocation.x > 63) or
            (tempLocation.y < 0) or (tempLocation.y > 60) or                        // map boarders
            (game.collisionTiles[tempLocation.x.toInt()][tempLocation.y.toInt()]) or     // origin
            (game.collisionTiles[tempLocation.x.toInt()+1][tempLocation.y.toInt()]) or   // right bottom
            (game.collisionTiles[tempLocation.x.toInt()+1][tempLocation.y.toInt()+1]) or // right top
            (game.collisionTiles[tempLocation.x.toInt()][tempLocation.y.toInt()+1])) {   // left top
            movement = Vector2(0f, 0f)
        }

        // update to player
        game.self.update(movement)

        // Net
        if (game.onlineMode) { game.NET.updateLobby() }
        else { Gdx.app.log("Net", game.decodePlayer(game.self.encode())) }
        if (game.messageReceived.isNotEmpty()) {
            val buffer = ByteBuffer.wrap(game.messageReceived)

            if (buffer.get().toInt() == 127) {  // start game message
                // set identity and position
                game.self.setIdentity(Identity.fromId(buffer.get()))
                game.self.update(buffer.getFloat(), buffer.getFloat(), Actions.NONE)
                Gdx.app.log("Net", "Game start , player's identity is ${game.self.getIdentity()}")

                game.messageReceived = ByteArray(0)  // reset message
                game.NET.gameStarted()  // send confirm message

                // set screen to Game Main
                game.screen = GameMain(game)
                this@GameLobby.dispose()
            }
        }
    }

    private fun Draw() {
        ScreenUtils.clear(Color.BLACK)

        // camera update
        game.orthographicCamera.position.x = game.self.getLocation().x + 0.5f
        game.orthographicCamera.position.y = game.self.getLocation().y + 0.5f
        game.orthographicCamera.update()

        // map render
        game.tiledMapRenderer.setView(game.orthographicCamera)
        game.tiledMapRenderer.render()

        game.viewport.apply()
        game.batch.projectionMatrix = game.viewport.camera.combined

        // batch players
        game.batch.begin()
        game.players.forEach { player -> player.getSprite().draw(game.batch) }
        game.batch.end()

        // draw stage
        game.stage.act(delta)
        game.stage.draw()
        Gdx.gl.glGetError() // catch OpenGL Error
    }

    override fun render(delta: Float) {
        PlayerInputs()
        GameLogic()
        Draw()
    }

    override fun resize(width: Int, height: Int) {
        game.viewport.update(width, height, true)
        game.stage.viewport.update(width, height, true)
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
        exitButton.remove()
    }
}
