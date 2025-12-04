package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Gdx
import com.badlogic.gdx.Net
import com.badlogic.gdx.net.Socket
import java.io.IOException
import java.io.InputStream
import java.io.OutputStream
import java.nio.ByteBuffer
import java.net.InetAddress


class NetHandler(private val game: Main, private val hostAddress: String, private val portNumber: Int) {
    private val socket: Socket
    private val inputStream: InputStream
    private val outputStream: OutputStream
    private val listenerThread: Thread

    init {
        socket = Gdx.net.newClientSocket(Net.Protocol.TCP, hostAddress, portNumber, null)
        inputStream = socket.inputStream
        outputStream = socket.outputStream
        outputStream.flush()

        listenerThread = Thread {
            while (!Thread.currentThread().isInterrupted) {
                try {
                    val tempMessage: ByteArray = ByteArray(1024)
                    inputStream.read(tempMessage)
                    if (tempMessage.isNotEmpty()) {
                        if (game.inGame && tempMessage[0] < 100) {  // first byte less than 100 , player info
                            if (tempMessage[0].toInt() != 0) translatePlayerMessage(tempMessage)
                            else Gdx.app.log("Net", "Receiving 0 index message")
                        } else {
                            game.messageReceived = tempMessage
                        }
                    }
                } catch (e: IOException) {
                    println("Network error: ${e.message}")
                    break
                }
            }
        }
    }

    fun send(message: ByteArray) {
        outputStream.write(message)
        outputStream.flush()
    }

    fun start() {
        if (!listenerThread.isAlive) listenerThread.start()
    }

    fun stop() {
        listenerThread.interrupt()
    }

    fun dispose() {
        listenerThread.interrupt()
        socket.dispose()
    }

    fun requestServer() {
        val buffer = ByteBuffer.allocate(1)

        buffer.put(127.toByte())

        send(buffer.array())
    }

    fun requestServer(playerInfo: ByteArray) {
        val buffer = ByteBuffer.allocate(1 + playerInfo.size)

        buffer.put(127.toByte())
        buffer.put(playerInfo)

        send(buffer.array())
    }

    fun createServer() {
        val bytePlayer = game.self.encode()
        val buffer = ByteBuffer.allocate(1 + bytePlayer.size)

        buffer.put(126.toByte())
        buffer.put(bytePlayer)

        send(buffer.array())
    }

    fun joinServer(address: String): Boolean {
        val buffer = ByteBuffer.allocate(7)
        val parts = address.split(":")
        val ipBytes = InetAddress.getByName(parts.dropLast(1).joinToString(":")).address
        val port = parts.last().toUShort()
        val portBytes = byteArrayOf((port.toInt() shr 8).toByte(), port.toByte())

        buffer.put(125.toByte())
        buffer.put(ipBytes)
        buffer.put(portBytes)

        send(buffer.array())

        while (true) {  // loop until message received
            if (game.messageReceived.isNotEmpty()) {
                val messageDecoded = ByteBuffer.wrap(game.messageReceived).get().toInt()
                game.messageReceived = ByteArray(0)  // clean message for next loop
                return messageDecoded == 127
            }
        }
    }

    fun leaveServer() {
        val buffer = ByteBuffer.allocate(1)

        buffer.put(124.toByte())

        send(buffer.array())
    }

    fun gameStarted() {
        val buffer = ByteBuffer.allocate(1)

        buffer.put(123.toByte())

        send(buffer.array())
    }

    fun updateLobby() {
        val bytePlayer = game.self.encode()
        val buffer = ByteBuffer.allocate(bytePlayer.size)

        buffer.put(bytePlayer)

        send(buffer.array())
    }

    fun updateGame() {
        val bytePlayer = game.self.encode()
        val buffer = ByteBuffer.allocate(bytePlayer.size)

        buffer.put(bytePlayer)

        send(buffer.array())
    }

    fun updateGame(pre: Int) {
        val bytePlayer = game.self.encode()
        val buffer = ByteBuffer.allocate(1 + bytePlayer.size)

        buffer.put(pre.toByte())
        buffer.put(bytePlayer)

        send(buffer.array())
    }

    fun taskFinish() {
        val buffer = ByteBuffer.allocate(1)

        buffer.put(127.toByte())

        send(buffer.array())
    }

    // Translate ByteArray to player data
    private fun translatePlayerMessage(message: ByteArray) {
        val buffer = ByteBuffer.wrap(message)

        // Read player numbers (1 byte)
        val playerNumb = buffer.get().toInt()

        // Get player information
        for (i in 1..playerNumb) {
            var tempTag = false
            val nameBytes = ByteArray(buffer.get().toInt())
            buffer.get(nameBytes)
            val name = String(nameBytes, Charsets.UTF_8)
            val x = buffer.getFloat()
            val y = buffer.getFloat()
            val action = Actions.fromId(buffer.get())

            for (player in game.players) {      // loop through all players
                if (player.checkName(name) && !game.self.checkName(name)) {   // check if match
                    player.update(x, y, action)
                    tempTag = true
                    break
                }
            }

            if (!tempTag) {  // new player
                val player = Player(name, game.texture)
                player.update(x, y, action)
                game.players.add(player)
            }
        }
    }

    /// Translate ByteArray to player data Array
    fun translateServerMessage(message: ByteArray): Map<String, String> {
        val buffer = ByteBuffer.wrap(message)

        // Read player numbers (1 byte)
        val numbServer = buffer.get().toInt()
        Gdx.app.log("Server", "$numbServer server(s) found")

        // Get server information
        val servers = mutableMapOf<String, String>()
        if (numbServer != 0) {
            for (i in 1..numbServer) {
                val nameBytes = ByteArray(buffer.get().toInt())
                val ipBytes = ByteArray(4)
                buffer.get(ipBytes)
                val ip = InetAddress.getByAddress(ipBytes).hostAddress
                val port = buffer.getShort().toUShort()
                buffer.get(nameBytes)
                val name = String(nameBytes, Charsets.UTF_8)
                servers[name] = "$ip:$port"
                Gdx.app.log("Server", "$i server is $ip:$port by $name")
            }
        }

        return servers
    }


}
