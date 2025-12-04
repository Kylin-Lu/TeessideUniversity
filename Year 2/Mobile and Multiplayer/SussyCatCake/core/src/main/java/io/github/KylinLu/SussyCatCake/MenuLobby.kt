package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.scenes.scene2d.ui.Dialog
import com.badlogic.gdx.scenes.scene2d.ui.Label
import com.badlogic.gdx.scenes.scene2d.ui.ScrollPane
import com.badlogic.gdx.scenes.scene2d.ui.Table
import com.badlogic.gdx.scenes.scene2d.ui.TextButton
import com.badlogic.gdx.scenes.scene2d.ui.Window
import com.badlogic.gdx.utils.Align
import com.badlogic.gdx.utils.Timer
import ktx.actors.onClickEvent

class MenuLobby(private val game: Main, private val menuMain: MenuMain) : Window("Join Lobby", game.skin) {
    private lateinit var serverList :Map<String, String>
    private val table = Table()
    private val header = Table(game.skin)
    private val scrollPane = ScrollPane(table, game.skin)
    private val backButton = TextButton("Back to Menu", game.skin)
    private val refreshTimer = Timer()

    init {
        isMovable = false // No drag
        isResizable = false // No resize

        setPosition((Gdx.graphics.width - width) / 2 - 280, (Gdx.graphics.height - height) / 2)

        defaults().pad(10f) // default pad
        table.defaults().pad(10f).left().align(Align.topLeft)

        // header labels
        header.add(Label("Host name", game.skin)).width(200f)
        header.add(Label("IP address", game.skin)).width(300f)
        header.add(Label("Join", game.skin)).width(100f)
        header.row()

        // score pane
        scrollPane.setFadeScrollBars(false)
        scrollPane.setFlickScroll(false)
        scrollPane.setScrollbarsVisible(true)
        scrollPane.setScrollingDisabled(false, true)
        scrollPane.setScrollBarPositions(false, true)
        scrollPane.setOverscroll(false, false)
        scrollPane.setFillParent(true)

        // add button on click event
        backButton.onClickEvent { event->
            menuMain.enableButtons()
            refreshTimer.clear()
            this@MenuLobby.clear()
            this@MenuLobby.remove() // remove from scene
        }

        // add to window
        add(header).growX().row()
        add(scrollPane).height(200f).growX().row()
        add(backButton).padTop(20f)

        // setup timer for requesting server every 5s
        refreshTimer.scheduleTask(object : Timer.Task() {
            override fun run() {
                Gdx.app.postRunnable { loadServers() }
            }
        }, 0f, 5f)

        pack()
    }

    private fun loadServers() {
        game.NET.requestServer()

        while (true) {  // loop until message received
            if (game.messageReceived.isNotEmpty()) {
                serverList = game.NET.translateServerMessage(game.messageReceived)
                game.messageReceived = ByteArray(0)  // clean message for next loop
                break
            }
        }

        table.clear()
        serverList.forEach { server ->
            table.apply {
                // Server info
                add(Label(server.key, game.skin)).padLeft(-20f).width(180f).height(30f)
                add(Label(server.value, game.skin)).width(280f).height(30f)

                // Join Button
                add(TextButton("Join", game.skin).apply {
                    onClickEvent { event -> connectToServer(server.value) }
                }).width(80f).height(30f)

                row()
            }
        }

        // refresh scroll pane
        scrollPane.scrollY = scrollPane.maxY
        table.pack()
        scrollPane.zIndex = 1
        scrollPane.invalidate()
        scrollPane.validate()
        scrollPane.layout()

        Gdx.app.postRunnable {
            println(
            )
        }
    }

    private fun connectToServer(address: String) {
        if (game.NET.joinServer(address)) {  // connection successful
            // set screen to Menu Lobby
            game.screen = GameLobby(game)
            menuMain.dispose()
            refreshTimer.clear()
            this@MenuLobby.clear()
        } else {  // failed to connect to the server
            Gdx.app.postRunnable {  // error dialog
                Dialog("Error", game.skin).apply {
                    text("Failed to join the server")
                    button("confirm")
                    show(stage)
                }
            }
        }
    }
}
