#include "GameController.h"
#include "PlayingState.h"
#include "StartState.h"
#include "GameOverState.h"
#include "Conditions.h"
#include "Canon.h"

GameController::GameController(SceneObjects* _scene)
{

	m_inputs = new InputManager();
	m_camera_manager = new CameraManager(0, m_inputs);
	m_camera = m_camera_manager->GetCamera();
	
	m_launcher = new Launcher(0.f, 54.f, 15.f, m_inputs, ProjectileKind::Light, _scene);
	m_predictory = new TrajectoryPredictory(m_launcher,_scene->getCanon()->GetPosition());

	m_game_context = GameContext(m_inputs, m_launcher, m_predictory, m_camera_manager, &m_camera, m_levelBuilder, _scene);
	StartState* s_State = m_state_machine.CreateState<StartState>();
	PlayingState* p_State = m_state_machine.CreateState<PlayingState>();
	GameOverState* g_State = m_state_machine.CreateState<GameOverState>();

	s_State->AddTransition(Conditions::GoingPlayingState, p_State);
	m_state_machine.Init(s_State, m_game_context);
}

void GameController::ProcessInput()
{
	m_state_machine.Update(m_game_context, GetFrameTime());
}
