package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Screen
import com.badlogic.gdx.audio.Music
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.graphics.OrthographicCamera
import com.badlogic.gdx.graphics.glutils.ShapeRenderer
import com.badlogic.gdx.maps.tiled.TiledMap
import com.badlogic.gdx.maps.tiled.TiledMapTileLayer
import com.badlogic.gdx.maps.tiled.TmxMapLoader
import com.badlogic.gdx.maps.tiled.renderers.OrthogonalTiledMapRenderer
import com.badlogic.gdx.math.Vector2
import com.badlogic.gdx.scenes.scene2d.ui.Dialog
import com.badlogic.gdx.utils.ScreenUtils
import ktx.math.plus
import ktx.math.times
import ktx.tiled.layer
import java.nio.ByteBuffer


class GameMain(private val game: Main) : Screen {
    // init of tiled map
    private val map: TiledMap = TmxMapLoader().load("maps/map1.tmx")
    private val layerWall: TiledMapTileLayer = map.layer("Wall") as TiledMapTileLayer

    // init of music
    private val music: Music = Gdx.audio.newMusic(Gdx.files.internal("music.mp3"))

    // task data
    private var currentTaskIndex: Int = -1
    private val taskLocation: Array<Vector2> = arrayOf(Vector2(1.5f, 23f), Vector2(43.5f, 60f))
    val taskFlag: Array<Boolean> = arrayOf(false, false)
    private var taskPTB: Task_PressTheButtons? = null
    private var taskMTS: Task_MatchTheShape? = null

    // base data
    private val speed: Float = 4f
    private var delta: Float = -1f
    private var CD: Float = -1f
    private var CDTimer: Float = 0f
    private var immobilizedTime: Float = -1f
    private var immobilizeTimer: Float = 0f
    private var playerAlive: Boolean = true
    private var movement: Vector2 = Vector2(0f, 0f)
    private var tempLocation: Vector2 = Vector2(0f, 0f)


    init {
        game.settingsWindow.gameMain = this // assign GameMain of MenuSettings
        game.stage.clear() // clear the stage

        // check if android and launch touchpad and buttons
        if (game.android) { // init of touchpad if android
            Gdx.app.log("Game", "Touchpad launched") // check if android
            game.enableTouchpad()
            game.enableButtons()
        }

        // music
        music.isLooping = true;
        music.volume = game.volume;

        // mpa and collision
        game.tiledMapRenderer = OrthogonalTiledMapRenderer(map, (1/game.tileSize))
        layerWall.let { layer ->
            for (x in 0 until 64) {
                for (y in 0 until 64) {
                    game.collisionTiles[x][y] = layer.getCell(x, y) != null
                }
            }
        }

        // information dialog
        val info = if (game.self.getIdentity() == Identity.SesameCake) {
            "Your job is to eliminate all other creatures"
        } else {
            "Your job is to complete the tasks"
        }
        Gdx.app.postRunnable {
            Dialog("Identity", game.skin).apply {
                text("You are ${game.self.getIdentity()}")
                text(info)
                button("Got it !")
                show(game.stage)
            }
        }

        // cd setup
        CD = when (game.self.getIdentity()) {
            Identity.SesameCake -> 20f
            Identity.PureSugarChild -> -1f
            Identity.WisteriaCake -> 60f
            Identity.LuckySnack -> -1f
            Identity.ShaderCake -> 30f
            Identity.NONE -> -1f
        }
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
            ((game.collisionTiles[tempLocation.x.toInt()][tempLocation.y.toInt()]) or     // origin
            (game.collisionTiles[tempLocation.x.toInt()+1][tempLocation.y.toInt()]) or   // right bottom
            (game.collisionTiles[tempLocation.x.toInt()+1][tempLocation.y.toInt()+1]) or // right top
            (game.collisionTiles[tempLocation.x.toInt()][tempLocation.y.toInt()+1])     // left top
            and playerAlive)) {
            movement = Vector2(0f, 0f)
        }

        // skill cast check
        if (game.self.getAction() == Actions.SKILL && (CDTimer <= CD || CD == -1f)) { // in cd or passive skill
            game.self.update(Actions.NONE)
        }

        // immobilized
        if (immobilizeTimer != -1f && immobilizeTimer <= immobilizedTime) {
            movement = Vector2(0f, 0f)
        } else if (immobilizeTimer > immobilizedTime) immobilizeTimer = -1f

        // update to player
        game.self.update(movement)

        // Net
        if (game.onlineMode && playerAlive) { game.NET.updateGame() ; }
        else { Gdx.app.log("Net", game.decodePlayer(game.self.encode())) }
        if (game.messageReceived.isNotEmpty()) {  // message other than playerInfo received
            val buffer = ByteBuffer.wrap(game.messageReceived)
            val tempIndex = buffer.get().toInt()

            when (tempIndex) {
                127 -> {  // game ends message
                    val resultIndex = buffer.get().toInt()
                    if (resultIndex == 1) {         // creatures win
                        Dialog("Game Ends", game.skin).apply {
                            text("Creatures Win")
                            button("Got it")
                            show(game.stage)
                        }
                    } else if (resultIndex == 2) {  // imposter win
                        Dialog("Game Ends", game.skin).apply {
                            text("Imposter Win")
                            button("Got it")
                            show(game.stage)
                        }
                    }
                }
                126 -> {  // body found voting
                    Gdx.app.log("Game", "voting start , reason - body found")
                }
                125 -> {  // button pressed voting
                    Gdx.app.log("Game", "voting start , reason - button pressed")
                }
                124 -> {  // meeting end
                    Gdx.app.log("Game", "meeting end , player {temp} out")
                }
                123 -> {  // player start task
                    for (location in taskLocation) {
                        if (game.MATHS.isReachable(game.self.getLocation(), location)) {
                            val tempIndex = taskLocation.indexOf(location)
                            currentTaskIndex = tempIndex
                            Gdx.app.log("Game", "start task with index $tempIndex")

                            if (!taskFlag[tempIndex]) {
                                when (tempIndex) {
                                    0 -> {  // Press the buttons
                                        if (taskPTB == null) taskPTB = Task_PressTheButtons(game, this)
                                        game.stage.addActor(taskPTB)
                                    }

                                    1 -> {  // Match the shapes
                                        if (taskMTS == null) taskMTS = Task_MatchTheShape(game, this)
                                        game.stage.addActor(taskMTS)
                                    }
                                }
                            }
                        }
                    }
                }
                122 -> {  // player finish task
                    Gdx.app.log("Game", "Player task finished")
                    // set flag to true and reset index
                    taskFlag[currentTaskIndex] = true
                    currentTaskIndex = -1
                }
                121 -> {  // skill used
                    Gdx.app.log("Game", "Player skill casted")
                    CDTimer = 0f // reset the timer
                }
                120 -> {  // apply skill
                    val tempID = buffer.get().toInt()
                    when (tempID) {
                        1 -> {  // Troublemaker - pass a bomb to player , not valid yet
                            Gdx.app.log("Error", "Skill Troublemaker not implement yet")
                        }
                        2 -> {  // Pure Sugar Child - immobilized for 10s
                            immobilizedTime = 10f
                            immobilizeTimer = 0f
                        }
                        5 -> {  // Shader Cake - immobilized for 4s
                            immobilizedTime = 4f
                            immobilizedTime = 0f
                        }
                        6 -> {  // Lambda - revive
                            Gdx.app.log("Error", "Skill Lambda not implement yet")
                        }
                    }
                }
                119 -> {  // player dead
                    Dialog("Dead", game.skin).apply {
                        text("You have been killed !")
                        button("Oh no !")
                        show(game.stage)
                    }
                    playerAlive = false
                    game.self.update(Actions.DEAD)
                    game.self.getSprite().setAlpha(0.2f)
                }
            }

            game.messageReceived = ByteArray(0)  // empty the message for next message receive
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
        CDTimer += delta
        if (immobilizeTimer != -1f) immobilizeTimer += delta
        PlayerInputs()
        GameLogic()
        Draw()
    }

    override fun resize(width: Int, height: Int) {
        game.viewport.update(width, height, true)
        game.stage.viewport.update(width, height, true)
    }

    override fun pause() {
        music.pause()
    }

    override fun resume() {
        music.play()
    }

    override fun show() {
        music.play()
    }

    override fun hide() {
        music.pause()
    }

    override fun dispose() {
        game.stage.clear()
        music.dispose()
    }
}
