// BismIllahIRRahmaanIRRaheem

#include <runtime/exposition.h>
#include <runtime/game.h>
#include <graphics/IGraphicsPipeline.h>
#include <graphics/IGraphicsScene.h>
#include <graphics/freeflycam.h>
#define GB_MATH_IMPLEMENTATION
#include <gb_math.h>
#include <core/corertdebug.h>

static scythe::IGraphicsScene* g_iScene;
static scythe::IGraphicsPipeline* g_iPipeline;
static scythe::FreeflyCamera g_Camera;
static scythe::ObjectID g_Object;
static scythe::ClumpID g_Clump;
static scythe::LightID g_Light;
void start_game() {
	scythe::CreateGraphicsScene(g_iScene, scythe::g_iGraphicsDevice);
	SC_ASSERT(g_iScene);
	scythe::CreatePhongGraphicsPipeline(g_iPipeline, scythe::g_iGraphicsDevice);
	SC_ASSERT(g_iPipeline);
	g_Object = g_iScene->CreateObject(3 * 32, 6, 32);
	float32 m_ClumpData[3*8] = {
		-0.5f, -0.5f, 0.0f,    0.0f, 1.0f,   0.0f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.0f,    1.0f, 1.0f,   0.0f, 0.0f, 1.0f,
		0.0f,  0.5f, 0.0f,    0.5f, 0.0f,   0.0f, 0.0f, 1.0f
	};
	uint16 m_ClumpIndices[3] = { 0, 1, 2 };
	scythe::CLUMP_METADATA m_ClumpMetadata = {};
	m_ClumpMetadata.Parent = g_Object;
	m_ClumpMetadata.NumIndexBufferBytes = 6;
	m_ClumpMetadata.NumIndices = 3;
	m_ClumpMetadata.NumVertexBufferBytes = 3 * 32;
	m_ClumpMetadata.NumVertices = 3;
	gb_mat4_identity((gbMat4*)&m_ClumpMetadata.Transform);
	g_Clump = g_iScene->CreateClump(m_ClumpMetadata, m_ClumpData, m_ClumpIndices);
	g_Camera.Teleport({ 0, 0, 2 });
	scythe::LIGHT_METADATA m_LightMetadata = {};
	m_LightMetadata.Range = 1000.0f;
	m_LightMetadata.Position = { 0, 0, 0 };
	m_LightMetadata.Color = { 0.5f, 0.0f, 0.5f };
	g_Light = g_iScene->CreateLight(m_LightMetadata);
}
float3 g_LightPosition(0, 0, 0);
bool update_game() {
	// light pos
	{
		if (scythe::g_pWindow->GetKey(scythe::Key::W)) {
			g_LightPosition.z += static_cast<float>(scythe::g_DeltaTime);
		}
		if (scythe::g_pWindow->GetKey(scythe::Key::S)) {
			g_LightPosition.z -= static_cast<float>(scythe::g_DeltaTime);
		}
		g_iScene->UpdateLight(g_Light, g_LightPosition);
	}
	// camera stuff
	{
		uint2 m_WindowSize;
		scythe::g_pWindow->GetSize(m_WindowSize);
		g_Camera.Update(scythe::g_DeltaTime, 60.0f, m_WindowSize.x / static_cast<float>(m_WindowSize.y));
	}
	// rendering
	{
		matrix4x4 m_PV;
		g_Camera.GetMatrix(m_PV);
		float3 m_EyePos;
		g_Camera.GetPosition(m_EyePos);
		g_iScene->Render(g_iPipeline, m_PV, m_EyePos);
	}
	g_iPipeline->Update();
	return !scythe::g_pWindow->ShouldClose();
}
void end_game() {
	g_iPipeline->Dismiss();
	g_iScene->DismissLight(g_Light);
	g_iScene->DismissClump(g_Clump);
	g_iScene->DismissObject(g_Object);
	g_iScene->Dismiss();
}