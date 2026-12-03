// BismIllahIRRahmaanIRRaheem
/* simple demo: a spinning, phong lit cube */

#include <runtime/game.h>
#include <runtime/exposition.h>
#include <graphics/IGraphicsScene.h>
#include <graphics/IGraphicsPipeline.h>
#include <core/corertdebug.h>
#define GB_MATH_IMPLEMENTATION
#include <gb_math.h>
#include <string.h>

enum { DEMO_FACES = 6, DEMO_VERTICES = DEMO_FACES * 4, DEMO_INDICES = DEMO_FACES * 6, DEMO_VERTEX_FLOATS = 8 /* position, texcoord, normal */ };

static scythe::IGraphicsScene* g_iScene = NULL;
static scythe::IGraphicsPipeline* g_iPipeline = NULL;
static scythe::ClumpID g_CubeID = { 0, 0 };
static matrix4x4 g_PVMatrix;
static float3 g_CameraPosition = { 0.0f, 0.0f, 4.0f };
static float32 g_Angle = 0.0f;
static float32 g_BaseVertices[DEMO_VERTICES * DEMO_VERTEX_FLOATS]; /* the unrotated cube */
static float32 g_Vertices[DEMO_VERTICES * DEMO_VERTEX_FLOATS]; /* what is uploaded every frame */

// the phong shader lights in world space with the vertex normals, so the rotation has to be applied to the
// vertices (positions and normals) before rendering - a clump transform would only move the positions
static void demo_rotate_cube(float32 aAngle)
{
	gbMat4 m_RotationY, m_RotationX, m_Rotation;
	gb_mat4_rotate(&m_RotationY, gb_vec3(0.0f, 1.0f, 0.0f), aAngle);
	gb_mat4_rotate(&m_RotationX, gb_vec3(1.0f, 0.0f, 0.0f), aAngle * 0.5f);
	gb_mat4_mul(&m_Rotation, &m_RotationY, &m_RotationX);
	for (uint32 m_Vertex = 0; m_Vertex < DEMO_VERTICES; m_Vertex++) {
		const float32* p_Base = g_BaseVertices + m_Vertex * DEMO_VERTEX_FLOATS;
		float32* p_Out = g_Vertices + m_Vertex * DEMO_VERTEX_FLOATS;
		gbVec4 m_Position, m_Normal;
		gb_mat4_mul_vec4(&m_Position, &m_Rotation, gb_vec4(p_Base[0], p_Base[1], p_Base[2], 1.0f));
		gb_mat4_mul_vec4(&m_Normal, &m_Rotation, gb_vec4(p_Base[5], p_Base[6], p_Base[7], 0.0f)); /* w = 0: directions ignore translation */
		p_Out[0] = m_Position.x; p_Out[1] = m_Position.y; p_Out[2] = m_Position.z;
		p_Out[3] = p_Base[3]; p_Out[4] = p_Base[4];
		p_Out[5] = m_Normal.x; p_Out[6] = m_Normal.y; p_Out[7] = m_Normal.z;
	}
}

// builds a unit cube: every face has its own 4 vertices so the normals stay flat
static void demo_build_cube(float32* apVertices, uint16* apIndices)
{
	/* normal, then the two face axes - u x v == normal keeps the winding counter-clockwise seen from outside */
	static const float32 m_Faces[DEMO_FACES][9] = {
		{ 1, 0, 0,  0, 1, 0,  0, 0, 1 },
		{ -1, 0, 0,  0, 0, 1,  0, 1, 0 },
		{ 0, 1, 0,  0, 0, 1,  1, 0, 0 },
		{ 0, -1, 0,  1, 0, 0,  0, 0, 1 },
		{ 0, 0, 1,  1, 0, 0,  0, 1, 0 },
		{ 0, 0, -1,  0, 1, 0,  1, 0, 0 }
	};
	static const float32 m_Corners[4][2] = { { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f }, { -0.5f, 0.5f } };
	for (uint32 m_Face = 0; m_Face < DEMO_FACES; m_Face++) {
		const float32* p_Face = m_Faces[m_Face];
		for (uint32 m_Corner = 0; m_Corner < 4; m_Corner++) {
			float32* p_Vertex = apVertices + (m_Face * 4 + m_Corner) * DEMO_VERTEX_FLOATS;
			for (uint32 m_Axis = 0; m_Axis < 3; m_Axis++) {
				p_Vertex[m_Axis] = p_Face[m_Axis] * 0.5f + p_Face[3 + m_Axis] * m_Corners[m_Corner][0] + p_Face[6 + m_Axis] * m_Corners[m_Corner][1];
				p_Vertex[5 + m_Axis] = p_Face[m_Axis];
			}
			p_Vertex[3] = m_Corners[m_Corner][0] + 0.5f;
			p_Vertex[4] = m_Corners[m_Corner][1] + 0.5f;
		}
		uint16 m_Base = static_cast<uint16>(m_Face * 4);
		uint16* p_Index = apIndices + m_Face * 6;
		p_Index[0] = m_Base; p_Index[1] = m_Base + 1; p_Index[2] = m_Base + 2;
		p_Index[3] = m_Base; p_Index[4] = m_Base + 2; p_Index[5] = m_Base + 3;
	}
}

void start_game()
{
	scythe::CreateGraphicsScene(g_iScene, scythe::g_iGraphicsDevice);
	scythe::CreatePhongGraphicsPipeline(g_iPipeline, scythe::g_iGraphicsDevice);
	if (!g_iScene || !g_iPipeline) {
		SC_SMART_CHECK(false, "Demo scene or pipeline creation failed");
		return;
	}
	uint16 m_Indices[DEMO_INDICES];
	demo_build_cube(g_BaseVertices, m_Indices);
	memcpy(g_Vertices, g_BaseVertices, sizeof(g_Vertices));
	scythe::ObjectID m_Object = g_iScene->CreateObject(sizeof(g_Vertices), sizeof(m_Indices), DEMO_VERTEX_FLOATS * sizeof(float32));
	scythe::CLUMP_METADATA m_Clump;
	memset(&m_Clump, 0, sizeof(m_Clump));
	m_Clump.Parent = m_Object;
	gbMat4 m_Identity;
	gb_mat4_identity(&m_Identity);
	memcpy(&m_Clump.Transform, &m_Identity, sizeof(m_Clump.Transform)); /* the rotation lives in the vertices, so the clump itself never moves */
	m_Clump.NumVertexBufferBytes = sizeof(g_Vertices);
	m_Clump.NumIndexBufferBytes = sizeof(m_Indices);
	m_Clump.NumVertices = DEMO_VERTICES;
	m_Clump.NumIndices = DEMO_INDICES;
	g_CubeID = g_iScene->CreateClump(m_Clump, g_Vertices, m_Indices);
	/* a light's range is how far it reaches - too small a value leaves the cube black */
	scythe::LIGHT_METADATA m_Light;
	memset(&m_Light, 0, sizeof(m_Light));
	m_Light.Position = { 2.0f, 2.0f, 3.0f };
	m_Light.Range = 100.0f;
	m_Light.Color = { 1.0f, 1.0f, 1.0f };
	g_iScene->CreateLight(m_Light);
	gbMat4 m_Projection, m_View, m_PV;
	gb_mat4_perspective(&m_Projection, 1.0f, 800.0f / 600.0f, 0.1f, 100.0f);
	gb_mat4_look_at(&m_View, gb_vec3(g_CameraPosition.x, g_CameraPosition.y, g_CameraPosition.z), gb_vec3(0.0f, 0.0f, 0.0f), gb_vec3(0.0f, 1.0f, 0.0f));
	gb_mat4_mul(&m_PV, &m_Projection, &m_View);
	memcpy(&g_PVMatrix, &m_PV, sizeof(g_PVMatrix));
}

bool update_game()
{
	if (g_iScene && g_iPipeline) {
		g_Angle += static_cast<float32>(scythe::g_DeltaTime);
		demo_rotate_cube(g_Angle);
		g_iScene->UpdateClump(g_CubeID, g_Vertices, sizeof(g_Vertices));
		g_iScene->Render(g_iPipeline, g_PVMatrix, g_CameraPosition);
		g_iPipeline->Update();
	}
	return !scythe::g_pWindow->ShouldClose();
}

void end_game()
{
	/* the scene goes first: it must not outlive the pipeline that renders it */
	if (g_iScene) {
		g_iScene->Dismiss();
		g_iScene = NULL;
	}
	if (g_iPipeline) {
		g_iPipeline->Dismiss();
		g_iPipeline = NULL;
	}
}
