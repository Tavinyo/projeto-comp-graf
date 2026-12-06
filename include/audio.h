#pragma once

// sistema de audio usando miniaudio
ma_engine audio;
ma_sound musica, vento, passos, somKrampus, somVitoria, somJumpscare;
bool audioOk = false, temMusica = false, temVento = false;
bool temPassos = false, temKrampus = false, temVitoria = false, temJumpscare = false;

bool carregarLoop(ma_sound* s, const char* arquivo, ma_uint32 flags) {
    if (ma_sound_init_from_file(&audio, arquivo, flags, NULL, NULL, s) != MA_SUCCESS) {
        fprintf(stderr, "nao consegui abrir %s\n", arquivo);
        return false;
    }
    ma_sound_set_looping(s, MA_TRUE);
    return true;
}

void iniciarAudio() {
    if (ma_engine_init(NULL, &audio) != MA_SUCCESS) return;
    audioOk = true;

    temMusica = carregarLoop(&musica, "sons/Musica.mp3", MA_SOUND_FLAG_STREAM);
    if (temMusica) {
        ma_sound_set_spatialization_enabled(&musica, MA_FALSE);
        ma_sound_set_volume(&musica, 0.07f);
    }

    temVento = carregarLoop(&vento, "sons/WindWinter.wav", MA_SOUND_FLAG_STREAM);
    if (temVento) {
        ma_sound_set_spatialization_enabled(&vento, MA_FALSE);
        ma_sound_set_volume(&vento, 0.07f);
    }

    temPassos = carregarLoop(&passos, "sons/Passos.wav", 0);
    if (temPassos) {
        ma_sound_set_spatialization_enabled(&passos, MA_FALSE);
        ma_sound_set_volume(&passos, 0.3f);
    }

    // som 3d do krampus: volume maximo ate 2 unidades, zera a partir de 15
    temKrampus = carregarLoop(&somKrampus, "sons/krampus.wav", 0);
    if (temKrampus) {
        ma_sound_set_attenuation_model(&somKrampus, ma_attenuation_model_linear);
        ma_sound_set_min_distance(&somKrampus, 2.0f);
        ma_sound_set_max_distance(&somKrampus, 15.0f);
        ma_sound_set_rolloff(&somKrampus, 1.0f);
    }

    if (ma_sound_init_from_file(&audio, "sons/vitoria.mp3", 0, NULL, NULL, &somVitoria) == MA_SUCCESS) {
        temVitoria = true;
        ma_sound_set_spatialization_enabled(&somVitoria, MA_FALSE);
        ma_sound_set_volume(&somVitoria, 0.5f);
    }

    if (ma_sound_init_from_file(&audio, "sons/jumpscare.wav", 0, NULL, NULL, &somJumpscare) == MA_SUCCESS) {
        temJumpscare = true;
        ma_sound_set_spatialization_enabled(&somJumpscare, MA_FALSE);
        ma_sound_set_volume(&somJumpscare, 0.3f);
    }
}

void atualizarAudio(bool andando, bool correndo) {
    if (!audioOk) return;

    // o ouvinte fica sempre na posicao/direcao da camera
    float rad = yaw * PI / 180.0f;
    ma_engine_listener_set_position(&audio, 0, px, 1.7f, pz);
    ma_engine_listener_set_direction(&audio, 0, cos(rad), 0.0f, sin(rad));

    if (temKrampus) {
        ma_sound_set_position(&somKrampus, kx, 2.0f, kz);
        if (!inMenu && !ma_sound_is_playing(&somKrampus)) ma_sound_start(&somKrampus);
        if (inMenu) ma_sound_stop(&somKrampus);
    }

    if (temPassos) {
        ma_sound_set_pitch(&passos, correndo ? 1.5f : 1.0f); // acelera o passo quando corre
        if (andando && !ma_sound_is_playing(&passos)) ma_sound_start(&passos);
        if (!andando) ma_sound_stop(&passos);
    }

    // musica continua na pausa (esc), mas para e rebobina se ganhar ou perder
    if (temMusica) {
        if (gameResult != 0) {
            if (ma_sound_is_playing(&musica)) {
                ma_sound_stop(&musica);
                ma_sound_seek_to_pcm_frame(&musica, 0);
            }
        } else if (!inMenu && !ma_sound_is_playing(&musica)) {
            ma_sound_start(&musica);
        }
    }

    if (temVento) {
        if (!inMenu && !ma_sound_is_playing(&vento)) ma_sound_start(&vento);
        if (inMenu && ma_sound_is_playing(&vento))  ma_sound_stop(&vento);
    }
}

void tocarEfeito(const char* arquivo) {
    if (audioOk) ma_engine_play_sound(&audio, arquivo, NULL);
}