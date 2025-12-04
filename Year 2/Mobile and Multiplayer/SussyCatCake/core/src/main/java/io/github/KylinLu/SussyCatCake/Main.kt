package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Application
import com.badlogic.gdx.Game
import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Preferences
import com.badlogic.gdx.graphics.OrthographicCamera
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.BitmapFont
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.graphics.g2d.TextureAtlas
import com.badlogic.gdx.maps.tiled.renderers.OrthogonalTiledMapRenderer
import com.badlogic.gdx.scenes.scene2d.Stage
import com.badlogic.gdx.scenes.scene2d.ui.Button
import com.badlogic.gdx.scenes.scene2d.ui.Skin
import com.badlogic.gdx.scenes.scene2d.ui.Touchpad
import com.badlogic.gdx.utils.viewport.ExtendViewport
import com.badlogic.gdx.utils.viewport.FitViewport
import com.badlogic.gdx.utils.viewport.ScreenViewport
import java.nio.ByteBuffer


class Main : Game() {
    // libGDX
    lateinit var batch: SpriteBatch
    lateinit var font: BitmapFont
    lateinit var skin: Skin
    lateinit var stage: Stage
    lateinit var orthographicCamera: OrthographicCamera
    lateinit var viewport: ExtendViewport
    lateinit var self: Player
    lateinit var texture: Texture
    var tileSize: Float = 32f

    // base setting data
    lateinit var settingsWindow: MenuSettings
    lateinit var prefs: Preferences
    var name: String = ""
    var volume: Float = 0.5f
    var inGame:Boolean = false

    // android inputs
    lateinit var touchpad: Touchpad
    lateinit var interactButton: Button
    lateinit var skillButton: Button
    lateinit var settingsButton: Button

    // Networking
    val onlineMode: Boolean = true
    val hostAddress: String = "192.168.0.15"
    val portNumber = 4302
    var messageReceived: ByteArray = ByteArray(0)
    var players = mutableListOf<Player>()

    // handler
    lateinit var INPUT: InputHandler
    lateinit var NET: NetHandler
    lateinit var MATHS: MathsHandler

    // Global variables
    lateinit var tiledMapRenderer: OrthogonalTiledMapRenderer
    val collisionTiles = Array<BooleanArray>(64) { BooleanArray(64) { false } }
    var android: Boolean = false


    //////////////////////////////////////// libGDX ////////////////////////////////////////
    override fun create() {
        //////////////////////// Init ////////////////////////
        // main setup
        batch = SpriteBatch()
        font = BitmapFont()
        skin = Skin(Gdx.files.internal("skin/neon-ui.json"), TextureAtlas("skin/neon-ui.atlas"))
        stage = Stage(ScreenViewport(), batch)
        orthographicCamera = OrthographicCamera()
        viewport = ExtendViewport(16f, 9f, orthographicCamera)
        texture = Texture("bucket.png")
        self = Player("None", texture)

        // base setting data
        settingsWindow = MenuSettings(this)
        prefs = Gdx.app.getPreferences("Settings")
        name = prefs.getString("name", "None")
        volume = prefs.getFloat("volume", 0.5f)

        // init of handlers
        INPUT = InputHandler(this)
        MATHS = MathsHandler()
        if (onlineMode) NET = NetHandler(this, hostAddress, portNumber)

        //////////////////////// Android Controller ////////////////////////
        android  = (Gdx.app.type == Application.ApplicationType.Android)
        Gdx.app.log("Game", "Android is $android")

        // init of touchpad
        touchpad = Touchpad(10f, skin)
        touchpad.resetOnTouchUp = true
        touchpad.setSize(200f, 200f)
        touchpad.setPosition(60f, 60f)

        // init of buttons
        interactButton = Button(skin)
        interactButton.setSize(120f, 120f)
        interactButton.setPosition(960f, 40f)
        skillButton = Button(skin)
        skillButton.setSize(120f, 120f)
        skillButton.setPosition(1080f, 160f)
        settingsButton = Button(skin)
        settingsButton.setSize(80f, 80f)
        settingsButton.setPosition(20f, 620f)

        // direct to main menu window
        this.setScreen(MenuMain(this))
    }

    override fun pause() {
        // wait to be added
    }

    override fun resume() {
        // wai to be added
    }

    override fun dispose() {
        batch.dispose()
        font.dispose()
        skin.dispose()
        stage.dispose()
        tiledMapRenderer.dispose()
        if (onlineMode) NET.dispose()
        players.forEach { player ->
            player.dispose()
        }
    }

    fun enableTouchpad() {
        stage.addActor(touchpad)
    }

    fun disableTouchpad() {
        touchpad.remove()
    }

    fun enableButtons() {
        stage.addActor(interactButton)
        stage.addActor(skillButton)
        stage.addActor(settingsButton)
    }

    fun disableButtons() {
        interactButton.remove()
        skillButton.remove()
        settingsButton.remove()
    }

    //////////////////////////////////////// offline testing ////////////////////////////////////////
    fun decodePlayer(message: ByteArray): String {
        val buffer = ByteBuffer.wrap(message)
        var player = ""

        player += buffer.get()
        val nameBytes = ByteArray(player.toInt())
        buffer.get(nameBytes)
        player += " " + String(nameBytes, Charsets.UTF_8) + " "
        player += buffer.float.toString() + " "
        player += buffer.float.toString() + " "
        player += Actions.fromId(buffer.get()).toString() + " "

        return player
    }
}
