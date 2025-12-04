package io.github.KylinLu.SussyCatCake

import com.badlogic.gdx.Screen
import com.badlogic.gdx.graphics.Color
import com.badlogic.gdx.graphics.Texture
import com.badlogic.gdx.graphics.g2d.Sprite
import com.badlogic.gdx.graphics.g2d.SpriteBatch
import com.badlogic.gdx.utils.ScreenUtils
import com.badlogic.gdx.utils.viewport.FitViewport

class TestScreen : Screen {
    lateinit var spriteTexture : Texture
    lateinit var mysprite : Sprite
    lateinit var spriteBatch: SpriteBatch
    lateinit var viewport: FitViewport

    override fun dispose() {
        TODO("Not yet implemented")
    }

    override fun show() {
        spriteBatch = SpriteBatch()
        viewport = FitViewport(8f, 5f)
        spriteTexture = Texture("bucket.png")
        mysprite = Sprite(spriteTexture)
    }

    override fun render(delta: Float) {
        ScreenUtils.clear(Color.BLACK)
        viewport.apply()
        spriteBatch.projectionMatrix = viewport.camera.combined
        spriteBatch.begin()
        spriteBatch.draw(spriteTexture, 0f, 0f, 1f, 1f)
//        mysprite.draw(spriteBatch)
        spriteBatch.end()
    }

    override fun resize(width: Int, height: Int) {
        viewport.update(width, height, true)
    }

    override fun pause() {

    }

    override fun resume() {

    }

    override fun hide() {

    }

}
