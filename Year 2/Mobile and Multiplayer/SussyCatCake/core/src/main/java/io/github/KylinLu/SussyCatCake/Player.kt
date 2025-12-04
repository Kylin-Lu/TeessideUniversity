package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.Sprite
import com.badlogic.gdx.math.Vector2
import java.nio.ByteBuffer
import kotlin.math.sqrt


class Player(private var name: String, private var texture: Texture) {
    private var x: Float = 0f
    private var y: Float = 0f
    private var action: Actions = Actions.NONE
    private var identity: Identity = Identity.NONE
    private val sprite: Sprite = Sprite(texture)

    init {
        sprite.setSize(1f, 1f)
    }

    // getters and setters
    fun getName(): String { return name }
    fun getLocation(): Vector2 { return Vector2(x, y) }
    fun getSprite(): Sprite { return sprite }
    fun setName(newName: String) { name = newName }
    fun checkName(otherName: String): Boolean { return name == otherName }
    fun getIdentity(): Identity { return identity }
    fun setIdentity(newIdentity: Identity) { identity = newIdentity }
    fun getAction(): Actions { return action }

    // Update player's information
    fun update(newX: Float, newY: Float, newAction: Actions) {
        x = newX ; y = newY
        sprite.setPosition(newX, newY)
        action = newAction
    }

    fun update(movement: Vector2) {
        x += movement.x ; y += movement.y
        sprite.translate(movement.x, movement.y)
    }

    fun update(newAction: Actions){ action = newAction }

    // Get player data as ByteArray
    fun encode(): ByteArray {
        val nameBytes = name.toByteArray(Charsets.UTF_8) // name to UTF_8
        val buffer = ByteBuffer.allocate(1 + nameBytes.size + 4 + 4 + 1)

        // combine message (name length + name + x + y + action)
        buffer.put(nameBytes.size.toByte())
        buffer.put(nameBytes)
        buffer.putFloat(x)
        buffer.putFloat(y)
        buffer.put(action.id)

        return buffer.array()
    }

    fun dispose() { texture.dispose() }
}
