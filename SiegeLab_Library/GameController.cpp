#include "GameController.h"
#include "PlayingState.h"
#include "StartState.h"
#include "GameOverState.h"
#include "Conditions.h"
#include "Canon.h"

GameController::GameController(SceneObjects* _scene)
{
    InitRaylibWindow();
    m_inputs = new InputManager();
    m_camera_manager = new CameraManager(1, m_inputs);
    m_camera = m_camera_manager->GetCamera();

    m_launcher = new Launcher(
        0.f, 54.f, 15.f, m_inputs, ProjectileKind::Light, _scene);
    m_predictory = new TrajectoryPredictory(
        m_launcher, _scene->GetCanon()->GetPosition());
    m_level_builder = new LevelBuilder();
    m_damage_systeme = new DamageSysteme(_scene);
    _scene->GetPhysicWorld()->event_dispatcher->Subscribe(m_damage_systeme);

    m_game_context = GameContext(this,
        m_inputs, m_launcher, m_predictory, m_camera_manager, &m_camera,
        m_level_builder, _scene, m_damage_systeme);
    StartState* start_state = m_state_machine.CreateState<StartState>();
    PlayingState* playing_state = m_state_machine.CreateState<PlayingState>();
    GameOverState* game_over_state = m_state_machine.CreateState<GameOverState>();

    start_state->AddTransition(Conditions::GoingPlayingState, playing_state);
    playing_state->AddTransition(Conditions::GoingGameOverState, game_over_state);
    game_over_state->AddTransition(Conditions::GoingRestartGame, playing_state);
    m_state_machine.Init(start_state, m_game_context);
}

void GameController::ProcessInput()
{
    if (m_inputs->m_keys_down[KEY_THREE])
        m_camera_manager->ChangeCamera(CAMERA_ORBITAL);
    if (m_inputs->m_keys_down[KEY_FOUR])
        m_camera_manager->ChangeCamera(CAMERA_FREE);
    m_state_machine.Update(m_game_context, GetFrameTime());
}

void GameController::Restart()
{
    m_game_context.m_scene_objects->flushRemovals();
    m_level_builder->buildPillarCube(*m_game_context.m_scene_objects, *m_damage_systeme);
    m_camera_manager->Restart();
    m_launcher->Restart();

}

void GameController::Destroy()
{
    //il ne faut pas oublier de delete tout les new qu'on fait !!!
    delete m_inputs;
    delete m_camera_manager;
    delete m_launcher;
    delete m_predictory;
    delete m_level_builder;
    delete m_damage_systeme;
}

void GameController::InitRaylibWindow(float _screenWidth, float _screenHeight, int _targetFPS)
{
    InitWindow(_screenWidth, _screenHeight, "raylib [core] example - 3d camera mode");
    InitAudioDevice();

    SetTargetFPS(_targetFPS);               // Set our game to run at 60 frames-per-second
}


