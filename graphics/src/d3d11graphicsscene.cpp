// BismIllahIRRahmaanIRRaheem
/* d3d11 scene system impl */

// 1 selects the commented reference implementation of this file's methods, 0 selects the original stubs.
#define SC_REFERENCE 1
#include <d3d11graphicsscene.h>
#ifdef SC_ALLOW_D3D11
#include <ID3D11GraphicsPipeline.h>
#include <core/win32debug.h>

#define SC_IFNOTNULLRELEASE(ptr) do { if ((ptr)) { (ptr)->Release(); (ptr) = NULL; } } while (0)
#define SC_ARM_D11GS_LOCK() SC_WRITE_LOCK(h_GeneralMutex) /* writes only - reads stay unlocked */

static const uint32 g_VertexShaderBytecodeAlbedo[] = { 1128421444u, 2402879077u, 4141149369u, 3236055827u, 3179830628u, 1u, 1820u, 6u, 56u, 584u,
1316u, 1440u, 1648u, 1732u, 963538753u, 520u, 520u, 4294836736u, 468u, 52u,
2359297u, 3145728u, 3145728u, 2359296u, 3145729u, 0u, 65540u, 0u, 0u, 4294836736u,
83886161u, 2685337605u, 1056964608u, 1065353216u, 0u, 0u, 33554463u, 2147483653u, 2416902144u, 33554463u,
2147549189u, 2416902145u, 33554433u, 2147549184u, 2684354565u, 50331653u, 2147876864u, 2147483648u, 2700607489u, 50331650u,
2147549185u, 2158624768u, 2153054208u, 50331653u, 2147876864u, 2147483648u, 2700607490u, 50331650u, 2147614721u, 2158624768u,
2153054208u, 50331653u, 2147876864u, 2147483648u, 2700607491u, 50331650u, 2147745793u, 2158624768u, 2153054208u, 50331653u,
2147680256u, 2147483648u, 2699952132u, 50331650u, 2148007937u, 2153054208u, 2147483648u, 67108868u, 2148466688u, 2418278400u,
2694119429u, 2691301381u, 50331657u, 3221487616u, 2162425857u, 2162425856u, 33554433u, 2147549185u, 2684354561u, 33554433u,
2147614721u, 2684354562u, 33554433u, 2147745793u, 2684354563u, 33554433u, 2148007937u, 2684354564u, 50331657u, 2147549185u,
2162425857u, 2162425856u, 33554433u, 2147549186u, 2689925121u, 33554433u, 2147614722u, 2689925122u, 33554433u, 2147745794u,
2689925123u, 33554433u, 2148007938u, 2689925124u, 50331657u, 2147614721u, 2162425858u, 2162425856u, 33554433u, 2147549186u,
2701066241u, 33554433u, 2147614722u, 2701066242u, 33554433u, 2147745794u, 2701066243u, 33554433u, 2148007938u, 2701066244u,
50331657u, 2147549184u, 2162425858u, 2162425856u, 67108868u, 3221422080u, 2147483648u, 2699296768u, 2162425857u, 33554433u,
3221749760u, 2147483648u, 33554433u, 3758292992u, 2430861313u, 65535u, 1380206675u, 724u, 65600u, 181u,
67108953u, 2133574u, 0u, 4u, 50331743u, 1052786u, 0u, 50331743u, 1052722u, 1u,
67108967u, 1057010u, 0u, 1u, 50331749u, 1056818u, 1u, 33554536u, 2u, 100663350u,
1048594u, 0u, 2129930u, 0u, 0u, 100663350u, 1048610u, 0u, 2129930u, 0u,
1u, 100663350u, 1048642u, 0u, 2129930u, 0u, 2u, 100663350u, 1048706u, 0u,
2129930u, 0u, 3u, 83886134u, 1048690u, 1u, 1053254u, 0u, 83886134u, 1048706u,
1u, 16385u, 1065353216u, 117440529u, 1056786u, 0u, 1052230u, 0u, 1052230u, 1u,
100663350u, 1048594u, 0u, 2129946u, 0u, 0u, 100663350u, 1048610u, 0u, 2129946u,
0u, 1u, 100663350u, 1048642u, 0u, 2129946u, 0u, 2u, 100663350u, 1048706u,
0u, 2129946u, 0u, 3u, 117440529u, 1056802u, 0u, 1052230u, 0u, 1052230u,
1u, 184549391u, 1048594u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u, 2132710u,
0u, 0u, 184549391u, 1048610u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u,
2132710u, 0u, 1u, 184549391u, 1048642u, 0u, 16386u, 1056964608u, 1056964608u, 0u,
0u, 2132710u, 0u, 2u, 184549391u, 1048706u, 0u, 16386u, 1056964608u, 1056964608u,
0u, 0u, 2132710u, 0u, 3u, 117440529u, 1056834u, 0u, 1052230u, 0u,
1052230u, 1u, 100663350u, 1048594u, 0u, 2129978u, 0u, 0u, 100663350u, 1048610u,
0u, 2129978u, 0u, 1u, 100663350u, 1048642u, 0u, 2129978u, 0u, 2u,
100663350u, 1048706u, 0u, 2129978u, 0u, 3u, 117440529u, 1056898u, 0u, 1052230u,
0u, 1052230u, 1u, 83886134u, 1056818u, 1u, 1052742u, 1u, 16777278u, 1413567571u,
116u, 24u, 2u, 0u, 4u, 8u, 0u, 0u, 1u, 0u,
0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
15u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
1178944594u, 200u, 1u, 72u, 1u, 28u, 4294837248u, 2304u, 160u, 60u,
0u, 0u, 0u, 0u, 0u, 1u, 1u, 1702129225u, 1801539698u, 2880154368u,
60u, 1u, 96u, 64u, 0u, 0u, 120u, 0u, 64u, 2u,
144u, 0u, 1851880020u, 1919903347u, 1769234797u, 1632464495u, 2020176500u, 2880154368u, 196611u, 262148u,
0u, 0u, 1919117645u, 1718580079u, 1378361460u, 1279795241u, 1394625619u, 1701077352u, 1866670194u, 1818849389u,
824210021u, 3223088u, 1313297225u, 76u, 2u, 8u, 56u, 0u, 0u, 3u,
0u, 1799u, 65u, 0u, 0u, 3u, 1u, 771u, 1230196560u, 1313818964u,
1480938496u, 1380929347u, 2880110660u, 1313297231u, 80u, 2u, 8u, 56u, 0u, 1u,
3u, 0u, 15u, 68u, 0u, 0u, 3u, 1u, 3075u, 1348425299u,
1414091599u, 5132105u, 1129858388u, 1146244943u, 2880154368u, };

static const uint32 g_PixelShaderBytecodeAlbedo[] = { 1128421444u, 1375268566u, 1200379889u, 3503995554u, 238599292u, 1u, 696u, 6u, 56u, 164u,
272u, 396u, 556u, 644u, 963538753u, 100u, 100u, 4294902272u, 60u, 40u,
2621440u, 2621440u, 2621440u, 2359297u, 2621440u, 0u, 4294902272u, 33554463u, 2147483648u, 2952986624u,
33554463u, 2415919104u, 2685339648u, 50331714u, 2148466688u, 2967732224u, 2699298816u, 33554433u, 2148468736u, 2162425856u,
65535u, 1380206675u, 100u, 64u, 25u, 50331738u, 1073152u, 0u, 67115096u, 1077248u,
0u, 21845u, 50335842u, 1052722u, 1u, 50331749u, 1057010u, 0u, 150995013u, 1057010u,
0u, 1052742u, 1u, 1080902u, 0u, 1073152u, 0u, 16777278u, 1413567571u, 116u,
2u, 0u, 0u, 2u, 0u, 0u, 0u, 1u, 0u, 0u,
0u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 0u, 0u,
0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 1178944594u,
152u, 0u, 0u, 2u, 28u, 4294902784u, 2304u, 112u, 92u, 3u,
0u, 0u, 0u, 0u, 1u, 1u, 102u, 2u, 5u, 4u,
4294967295u, 0u, 1u, 13u, 1632853863u, 1701605485u, 1600585842u, 1954047316u, 6648437u, 1919117645u,
1718580079u, 1378361460u, 1279795241u, 1394625619u, 1701077352u, 1866670194u, 1818849389u, 824210021u, 3223088u, 1313297225u,
80u, 2u, 8u, 56u, 0u, 1u, 3u, 0u, 15u, 68u,
0u, 0u, 3u, 1u, 771u, 1348425299u, 1414091599u, 5132105u, 1129858388u, 1146244943u,
2880154368u, 1313297231u, 44u, 1u, 8u, 32u, 0u, 0u, 3u, 0u,
15u, 1415534163u, 1162302017u, 2880110676u, };

bool scythe::D3D11GraphicsScene::Create(IGraphicsDevice* aiGraphicsDevice)
{
	/* the lock is only held while the members are reset - the failure paths below call Dismiss, which needs the mutex free */
	{
		SC_ARM_D11GS_LOCK();
		i_GraphicsDevice = static_cast<D3D11GraphicsDevice*>(aiGraphicsDevice);
		i_AlbedoConstantBuffer = NULL;
		i_AlbedoPixelShader = NULL;
		i_AlbedoVertexShader = NULL;
		i_InputLayout = NULL;
		i_WhiteSampler = NULL;
		i_WhiteTexture = NULL;
		i_WhiteTextureSRV = NULL;
	}
	// albedo constant buffer creation
	{
		D3D11_BUFFER_DESC m_ConstantBufferDesc = {};
		m_ConstantBufferDesc.ByteWidth = sizeof(matrix4x4);
		m_ConstantBufferDesc.Usage = D3D11_USAGE_DYNAMIC; /* it is constantly updated - this allows for the driver to optimize it more */
		m_ConstantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		m_ConstantBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateBuffer(&m_ConstantBufferDesc, NULL, &i_AlbedoConstantBuffer), "Failed to create albedo constant buffer");
	}
	// albedo shader creation
	{
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateVertexShader(g_VertexShaderBytecodeAlbedo, sizeof(g_VertexShaderBytecodeAlbedo), NULL, &i_AlbedoVertexShader), "Failed to create albedo vertex shader");
	}
	{
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreatePixelShader(g_PixelShaderBytecodeAlbedo, sizeof(g_PixelShaderBytecodeAlbedo), NULL, &i_AlbedoPixelShader), "Failed to create albedo pixel shader");
	}
	// albedo input layout creation
	{
		D3D11_INPUT_ELEMENT_DESC m_InputElementDesc[2];
		memset(m_InputElementDesc, 0, sizeof(m_InputElementDesc));
		m_InputElementDesc[0].SemanticName = "POSITION";
		m_InputElementDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
		m_InputElementDesc[0].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
		m_InputElementDesc[1].SemanticName = "TEXCOORD";
		m_InputElementDesc[1].Format = DXGI_FORMAT_R32G32_FLOAT;
		m_InputElementDesc[1].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateInputLayout(m_InputElementDesc, 2, g_VertexShaderBytecodeAlbedo, sizeof(g_VertexShaderBytecodeAlbedo), &i_InputLayout), "Failed to create albedo input layout");
	}
	// white texture creation
	{
		D3D11_TEXTURE2D_DESC m_WhiteTextureDesc;
		memset(&m_WhiteTextureDesc, 0, sizeof(m_WhiteTextureDesc));
		m_WhiteTextureDesc.Width = 1;
		m_WhiteTextureDesc.Height = 1;
		m_WhiteTextureDesc.MipLevels = 1;
		m_WhiteTextureDesc.ArraySize = 1;
		m_WhiteTextureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		m_WhiteTextureDesc.SampleDesc.Count = 1;
		m_WhiteTextureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		uint32 m_WhitePixelData = 0xFFFFFFFF; // R255	G255	B255	A255
		D3D11_SUBRESOURCE_DATA m_WhiteSubresourceData;
		memset(&m_WhiteSubresourceData, 0, sizeof(m_WhiteSubresourceData));
		m_WhiteSubresourceData.pSysMem = &m_WhitePixelData;
		m_WhiteSubresourceData.SysMemPitch = sizeof(uint32);
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateTexture2D(&m_WhiteTextureDesc, &m_WhiteSubresourceData, &i_WhiteTexture), "Failed to create white texture");

	}
	// white texture shader resource view creation
	{
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateShaderResourceView(i_WhiteTexture, NULL, &i_WhiteTextureSRV), "Failed to create white texture SRV");
	}
	// white sampler creation
	{
		D3D11_SAMPLER_DESC m_WhiteSamplerDesc;
		memset(&m_WhiteSamplerDesc, 0, sizeof(m_WhiteSamplerDesc));
		m_WhiteSamplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
		m_WhiteSamplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
		m_WhiteSamplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
		m_WhiteSamplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
		m_WhiteSamplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		SC_WIN32_DISMISS_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateSamplerState(&m_WhiteSamplerDesc, &i_WhiteSampler), "Failed to create white sampler");
	}
	return true;
}

#if SC_REFERENCE
// Conventions of this reference implementation:
// - ObjectID / ClumpID / LightID are 1-based indexes; 0 means invalid. Dismissed slots are kept (NULL / Expired / Use == 0) so IDs never shift.
// - A clump owns a byte range of its object's vertex and index buffers (Start*BufferBytes, Num*BufferBytes).
// - Indices are absolute vertex indices into the object's vertex buffer; StartIndex is an absolute position in the index buffer (in indices).
// - Materials are opaque here: they are stored and validated by the owner, but drawing always uses the scene's white texture.
namespace scythe {
	// Column-major result of aPV * aModel (the model is applied first), the layout the vertex shaders expect.
	SC_SPECIAL_STATIC void MultiplySceneTransform(float32* apOut, const matrix4x4& aPV, const matrix4x4& aModel) {
		for (uint32 m_Column = 0; m_Column < 4; ++m_Column) {
			for (uint32 m_Row = 0; m_Row < 4; ++m_Row) {
				float32 m_Sum = 0.0f;
				for (uint32 m_K = 0; m_K < 4; ++m_K) {
					m_Sum += aPV.m[m_K * 4 + m_Row] * aModel.m[m_Column * 4 + m_K];
				}
				apOut[m_Column * 4 + m_Row] = m_Sum;
			}
		}
	}
	// The scene must already be locked by the caller. Returns NULL for 0, out of range or dismissed objects.
	SC_SPECIAL_STATIC D3D11Object* FindLiveObject(std::vector<D3D11Object*>& aObjects, ulargeint aID) {
		if (aID == 0 || aID > aObjects.size()) return NULL;
		return aObjects[aID - 1];
	}
	// The scene must already be locked by the caller. Returns NULL for invalid or expired clumps.
	SC_SPECIAL_STATIC ClearClumpD3D11* FindLiveClump(std::vector<D3D11Object*>& aObjects, ClumpID aClump) {
		D3D11Object* p_Object = FindLiveObject(aObjects, aClump.FatherID);
		if (!p_Object || aClump.ID == 0 || aClump.ID > p_Object->m_Clumps.size()) return NULL;
		ClearClumpD3D11* p_Clump = &p_Object->m_Clumps[aClump.ID - 1];
		return p_Clump->Expired ? NULL : p_Clump;
	}
	// Checks that a clump's byte ranges lie inside its object's buffers.
	SC_SPECIAL_STATIC bool ClumpRangesAreValid(const D3D11Object& aObject, const CLUMP_METADATA& aMetadata) {
		return aMetadata.StartVertexBufferBytes <= aObject.m_VertexBufferBytes &&
			aMetadata.NumVertexBufferBytes <= aObject.m_VertexBufferBytes - aMetadata.StartVertexBufferBytes &&
			aMetadata.StartIndexBufferBytes <= aObject.m_IndexBufferBytes &&
			aMetadata.NumIndexBufferBytes <= aObject.m_IndexBufferBytes - aMetadata.StartIndexBufferBytes;
	}
	// Checks that the indexed draw of a clump stays inside the clump's index range.
	SC_SPECIAL_STATIC bool ClumpDrawIsValid(const D3D11Object& aObject, const CLUMP_METADATA& aMetadata) {
		if (!ClumpRangesAreValid(aObject, aMetadata)) return false;
		if (aMetadata.StartIndexBufferBytes % sizeof(uint16) != 0) return false;
		const ulargeint m_FirstIndex = aMetadata.StartIndexBufferBytes / sizeof(uint16);
		const ulargeint m_IndexCapacity = aMetadata.NumIndexBufferBytes / sizeof(uint16);
		if (aMetadata.StartIndex < m_FirstIndex || aMetadata.StartIndex - m_FirstIndex > m_IndexCapacity) return false;
		return aMetadata.NumIndices <= m_IndexCapacity - (aMetadata.StartIndex - m_FirstIndex);
	}
	// Writes aBytes into aiBuffer at aStart. The caller must not hold the device context lock.
	SC_SPECIAL_STATIC void UploadBufferBytes(D3D11GraphicsDevice* aiDevice, ID3D11Buffer* aiBuffer, ulargeint aStart, ulargeint aBytes, const void* apData) {
		if (aBytes == 0) return;
		D3D11_BOX m_Box = {};
		m_Box.left = static_cast<UINT>(aStart);
		m_Box.right = static_cast<UINT>(aStart + aBytes);
		m_Box.bottom = 1;
		m_Box.back = 1;
		D3D11Context m_Context = aiDevice->GetContext();
		m_Context.i_Context->UpdateSubresource(aiBuffer, 0, &m_Box, apData, 0, 0);
	}
}

scythe::LightID scythe::D3D11GraphicsScene::CreateLight(const LIGHT_METADATA& aMetadata)
{
	SC_ARM_D11GS_LOCK();
	m_Lights.push_back(aMetadata);
	// Use is the shader-visible "light is active" flag; a light created with Use == 0 would never shine.
	m_Lights.back().Use = 1.0f;
	return { static_cast<ulargeint>(m_Lights.size()) };
}

scythe::ObjectID scythe::D3D11GraphicsScene::CreateObject(ulargeint aVertexBufferBytes, ulargeint aIndexBufferBytes, uint32 aStride)
{
	if (aVertexBufferBytes == 0 || aIndexBufferBytes == 0 || aStride == 0) {
		SC_SMART_CHECK(false, "Invalid object size or stride");
		return { 0 };
	}
	ID3D11Device* i_D3DDevice = static_cast<ID3D11Device*>(i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE));
	ID3D11Buffer* i_VertexBuffer = NULL;
	ID3D11Buffer* i_IndexBuffer = NULL;
	// Default-usage buffers are filled through UpdateSubresource, so no CPU access flags are needed.
	D3D11_BUFFER_DESC m_BufferDesc = {};
	m_BufferDesc.ByteWidth = static_cast<UINT>(aVertexBufferBytes);
	m_BufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	if (FAILED(i_D3DDevice->CreateBuffer(&m_BufferDesc, NULL, &i_VertexBuffer))) {
		SC_SMART_CHECK(false, "Failed to create vertex buffer for new object");
		return { 0 };
	}
	m_BufferDesc.ByteWidth = static_cast<UINT>(aIndexBufferBytes);
	m_BufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	if (FAILED(i_D3DDevice->CreateBuffer(&m_BufferDesc, NULL, &i_IndexBuffer))) {
		SC_SMART_CHECK(false, "Failed to create index buffer for new object");
		i_VertexBuffer->Release();
		return { 0 };
	}
	D3D11Object* p_NewObject = new D3D11Object; /* triviality is the reason for using new not sc_alloc; std::vector has a ctor and dtor */
	p_NewObject->i_VertexBuffer = i_VertexBuffer;
	p_NewObject->i_IndexBuffer = i_IndexBuffer;
	p_NewObject->m_VertexBufferBytes = aVertexBufferBytes;
	p_NewObject->m_IndexBufferBytes = aIndexBufferBytes;
	p_NewObject->m_Stride = aStride;
	SC_ARM_D11GS_LOCK();
	m_Objects.push_back(p_NewObject);
	return { static_cast<ulargeint>(m_Objects.size()) };
}

scythe::ClumpID scythe::D3D11GraphicsScene::CreateClump(const CLUMP_METADATA& aMetadata, float32* apVertexStartData, uint16* apIndexStartData)
{
	SC_ARM_D11GS_LOCK();
	D3D11Object* p_Object = FindLiveObject(m_Objects, aMetadata.Parent.ID);
	if (!p_Object) {
		SC_SMART_CHECK(false, "Clump parent object is invalid");
		return { 0, 0 };
	}
	if (!ClumpRangesAreValid(*p_Object, aMetadata)) {
		SC_SMART_CHECK(false, "Clump exceeds its object's buffers");
		return { 0, 0 };
	}
	if ((aMetadata.NumVertexBufferBytes && !apVertexStartData) || (aMetadata.NumIndexBufferBytes && !apIndexStartData)) {
		SC_SMART_CHECK(false, "Clump start data is missing");
		return { 0, 0 };
	}
	UploadBufferBytes(i_GraphicsDevice, p_Object->i_VertexBuffer, aMetadata.StartVertexBufferBytes, aMetadata.NumVertexBufferBytes, apVertexStartData);
	UploadBufferBytes(i_GraphicsDevice, p_Object->i_IndexBuffer, aMetadata.StartIndexBufferBytes, aMetadata.NumIndexBufferBytes, apIndexStartData);
	ClearClumpD3D11 m_Clump = { aMetadata, false };
	p_Object->m_Clumps.push_back(m_Clump);
	return { aMetadata.Parent.ID, static_cast<ulargeint>(p_Object->m_Clumps.size()) };
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, const matrix4x4& aTransform)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	p_Clump->Metadata.Transform = aTransform;
}

void scythe::D3D11GraphicsScene::UpdateClumpNumVertices(ClumpID aClump, uint16 aNumVertices)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	p_Clump->Metadata.NumVertices = aNumVertices;
}

void scythe::D3D11GraphicsScene::UpdateClumpNumIndices(ClumpID aClump, uint32 aNumIndices)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	// Render re-validates the draw against the clump's index range, so an oversized count is skipped, not drawn.
	p_Clump->Metadata.NumIndices = aNumIndices;
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, float32* apVertexData, ulargeint aCurrentAttemptedAllocationSize)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	// The new data may never exceed the bytes the clump already owns.
	if (aCurrentAttemptedAllocationSize > p_Clump->Metadata.NumVertexBufferBytes || (aCurrentAttemptedAllocationSize && !apVertexData)) {
		SC_SMART_CHECK(false, "Clump vertex update exceeds its allocation");
		return;
	}
	UploadBufferBytes(i_GraphicsDevice, m_Objects[aClump.FatherID - 1]->i_VertexBuffer, p_Clump->Metadata.StartVertexBufferBytes, aCurrentAttemptedAllocationSize, apVertexData);
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, uint16* apIndexData, ulargeint aCurrentAttemptedAllocationSize)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	if (aCurrentAttemptedAllocationSize > p_Clump->Metadata.NumIndexBufferBytes || (aCurrentAttemptedAllocationSize && !apIndexData)) {
		SC_SMART_CHECK(false, "Clump index update exceeds its allocation");
		return;
	}
	UploadBufferBytes(i_GraphicsDevice, m_Objects[aClump.FatherID - 1]->i_IndexBuffer, p_Clump->Metadata.StartIndexBufferBytes, aCurrentAttemptedAllocationSize, apIndexData);
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, IMaterial* aiMaterial)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	p_Clump->Metadata.iMaterial = aiMaterial;
}

void scythe::D3D11GraphicsScene::UpdateLight(LightID aLight, float3 aLightPos)
{
	SC_ARM_D11GS_LOCK();
	if (aLight.ID == 0 || aLight.ID > m_Lights.size() || m_Lights[aLight.ID - 1].Use == 0.0f) {
		SC_SMART_CHECK(false, "Cannot update an invalid or dismissed light");
		return;
	}
	m_Lights[aLight.ID - 1].Position = aLightPos;
}

void scythe::D3D11GraphicsScene::DismissClump(ClumpID& aClump)
{
	SC_ARM_D11GS_LOCK();
	ClearClumpD3D11* p_Clump = FindLiveClump(m_Objects, aClump);
	if (!p_Clump) return;
	// The slot stays allocated so the other clump IDs of the object remain valid.
	p_Clump->Expired = true;
	aClump.ID = 0;
	aClump.FatherID = 0;
}

void scythe::D3D11GraphicsScene::DismissObject(ObjectID aObject)
{
	D3D11Object* p_Object;
	{
		SC_ARM_D11GS_LOCK();
		p_Object = FindLiveObject(m_Objects, aObject.ID);
		if (!p_Object) return;
		m_Objects[aObject.ID - 1] = NULL;
	}
	// Resources are released explicitly before the object is deleted; the object has no destructor logic for them.
	SC_IFNOTNULLRELEASE(p_Object->i_IndexBuffer);
	SC_IFNOTNULLRELEASE(p_Object->i_VertexBuffer);
	delete p_Object;
}

void scythe::D3D11GraphicsScene::DismissLight(LightID aLight)
{
	SC_ARM_D11GS_LOCK();
	if (aLight.ID == 0 || aLight.ID > m_Lights.size() || m_Lights[aLight.ID - 1].Use == 0.0f) {
		SC_SMART_CHECK(false, "Cannot dismiss an invalid or dismissed light");
		return;
	}
	m_Lights[aLight.ID - 1].Use = 0.0f;
}

scythe::IGraphicsDevice* scythe::D3D11GraphicsScene::GetParent()
{
	return i_GraphicsDevice;
}

void scythe::D3D11GraphicsScene::Render(IGraphicsPipeline* aiPipeline, const matrix4x4& aPV, float3 aCameraPos)
{
	ID3D11GraphicsPipeline* i_Pipeline = dynamic_cast<ID3D11GraphicsPipeline*>(aiPipeline);
	if (!i_Pipeline || i_Pipeline->GetDevice() != i_GraphicsDevice) {
		SC_SMART_CHECK(false, "Scene pipeline is invalid or belongs to a different graphics device");
		return;
	}
	i_Pipeline->SetCameraPosition(aCameraPos);
	// Dismissed lights keep their slot with Use == 0; only live lights go to the pipeline.
	std::vector<LIGHT_METADATA> m_ActiveLights;
	for (const LIGHT_METADATA& r_Light : m_Lights) {
		if (r_Light.Use != 0.0f) m_ActiveLights.push_back(r_Light);
	}
	i_Pipeline->SetLights(m_ActiveLights);
	for (D3D11Object* p_Object : m_Objects) {
		if (!p_Object) continue;
		for (const ClearClumpD3D11& r_Clump : p_Object->m_Clumps) {
			const CLUMP_METADATA& r_Metadata = r_Clump.Metadata;
			if (r_Clump.Expired || r_Metadata.NumIndices == 0) continue;
			if (!ClumpDrawIsValid(*p_Object, r_Metadata)) {
				SC_SMART_CHECK(false, "Clump draw exceeds its buffer allocation");
				continue;
			}
			matrix4x4 m_Transform;
			MultiplySceneTransform(m_Transform.m, aPV, r_Metadata.Transform);
			i_Pipeline->SetTransform(m_Transform);
			i_Pipeline->SetRenderTexture(i_WhiteTextureSRV);
			i_Pipeline->SetRenderSampler(i_WhiteSampler);
			i_Pipeline->Render([&]() {
				D3D11Context m_Context = i_GraphicsDevice->GetContext();
				UINT m_Stride = p_Object->m_Stride;
				UINT m_Offset = 0;
				m_Context.i_Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
				m_Context.i_Context->IASetVertexBuffers(0, 1, &p_Object->i_VertexBuffer, &m_Stride, &m_Offset);
				m_Context.i_Context->IASetIndexBuffer(p_Object->i_IndexBuffer, DXGI_FORMAT_R16_UINT, 0);
				m_Context.i_Context->DrawIndexed(r_Metadata.NumIndices, static_cast<UINT>(r_Metadata.StartIndex), 0);
			});
		}
	}
	// Do not leave dangling references to scene-owned resources inside the pipeline.
	i_Pipeline->SetRenderTexture(NULL);
	i_Pipeline->SetRenderSampler(NULL);
}

// Draws straight into whatever target is currently bound, with the scene's own unlit albedo shaders.
void scythe::D3D11GraphicsScene::AlbedoRender(const matrix4x4& aPV)
{
	D3D11Context m_Context = i_GraphicsDevice->GetContext();
	ID3D11DeviceContext* i_Context = m_Context.i_Context;
	i_Context->PSSetShader(i_AlbedoPixelShader, NULL, 0);
	i_Context->VSSetShader(i_AlbedoVertexShader, NULL, 0);
	i_Context->VSSetConstantBuffers(0, 1, &i_AlbedoConstantBuffer);
	i_Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	i_Context->IASetInputLayout(i_InputLayout);
	i_Context->PSSetShaderResources(0, 1, &i_WhiteTextureSRV);
	i_Context->PSSetSamplers(0, 1, &i_WhiteSampler);
	for (D3D11Object* p_Object : m_Objects) {
		if (!p_Object) continue;
		// The albedo input layout reads position (3 floats) and texcoord (2 floats).
		if (p_Object->m_Stride < 5 * sizeof(float32)) {
			SC_SMART_CHECK(false, "Object vertex stride is too small for the albedo input layout");
			continue;
		}
		UINT m_Stride = p_Object->m_Stride;
		UINT m_Offset = 0;
		i_Context->IASetVertexBuffers(0, 1, &p_Object->i_VertexBuffer, &m_Stride, &m_Offset);
		i_Context->IASetIndexBuffer(p_Object->i_IndexBuffer, DXGI_FORMAT_R16_UINT, 0);
		for (const ClearClumpD3D11& r_Clump : p_Object->m_Clumps) {
			const CLUMP_METADATA& r_Metadata = r_Clump.Metadata;
			if (r_Clump.Expired || r_Metadata.NumIndices == 0) continue;
			if (!ClumpDrawIsValid(*p_Object, r_Metadata)) {
				SC_SMART_CHECK(false, "Clump draw exceeds its buffer allocation");
				continue;
			}
			// WRITE_DISCARD gives every draw its own copy of the matrix, so earlier queued draws are unaffected.
			D3D11_MAPPED_SUBRESOURCE m_Mapped = {};
			if (FAILED(i_Context->Map(i_AlbedoConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &m_Mapped))) {
				SC_SMART_CHECK(false, "Failed to map the albedo constant buffer");
				continue;
			}
			MultiplySceneTransform(static_cast<float32*>(m_Mapped.pData), aPV, r_Metadata.Transform);
			i_Context->Unmap(i_AlbedoConstantBuffer, 0);
			i_Context->DrawIndexed(r_Metadata.NumIndices, static_cast<UINT>(r_Metadata.StartIndex), 0);
		}
	}
}
#else
scythe::LightID scythe::D3D11GraphicsScene::CreateLight(const LIGHT_METADATA& aMetadata)
{
	SC_ARM_D11GS_LOCK();
	m_Lights.push_back(aMetadata);
	return { static_cast<uint32>(m_Lights.size()) };
}
#undef SC_RETURN_ON_FAILURE
#define SC_RETURN_ON_FAILURE { 0 }
scythe::ObjectID scythe::D3D11GraphicsScene::CreateObject(ulargeint aVertexBufferBytes, ulargeint aIndexBufferBytes, uint32 aStride)
{
	D3D11Object* p_NewObject = new D3D11Object; /* triviality is the reason for using new not sc_alloc; std::vector has a ctor and dtor */
	p_NewObject->m_VertexBufferBytes = aVertexBufferBytes;
	p_NewObject->m_IndexBufferBytes = aIndexBufferBytes;
	p_NewObject->m_Stride = aStride;
	// vertex buffer creation
	{
		D3D11_BUFFER_DESC m_VertexBufferDesc;
		memset(&m_VertexBufferDesc, 0, sizeof(m_VertexBufferDesc));
		m_VertexBufferDesc.ByteWidth = static_cast<UINT>(aVertexBufferBytes);
		m_VertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		SC_WIN32_RET_SMART_CHECK(static_cast<ID3D11Device*>(i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateBuffer(&m_VertexBufferDesc, NULL, &p_NewObject->i_VertexBuffer), "Failed to create vertex buffer for new object");
	}
	// index buffer creation
	{
		D3D11_BUFFER_DESC m_IndexBufferDesc;
		memset(&m_IndexBufferDesc, 0, sizeof(m_IndexBufferDesc));
		m_IndexBufferDesc.ByteWidth = static_cast<UINT>(aIndexBufferBytes);
		m_IndexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
		SC_WIN32_RET_SMART_CHECK(((ID3D11Device*)i_GraphicsDevice->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE))->CreateBuffer(&m_IndexBufferDesc, NULL, &p_NewObject->i_IndexBuffer), "Failed to create index buffer for new object");
	}
	SC_ARM_D11GS_LOCK();
	m_Objects.push_back(p_NewObject);
	return { static_cast<uint32>(m_Objects.size()) };
}
#undef SC_RETURN_ON_FAILURE
#define SC_RETURN_ON_FAILURE { 0, 0 }
scythe::ClumpID scythe::D3D11GraphicsScene::CreateClump(const CLUMP_METADATA& aMetadata, float32* apVertexStartData, uint16* apIndexStartData)
{
	static_cast<void>(aMetadata);
	static_cast<void>(apVertexStartData);
	static_cast<void>(apIndexStartData);
	return { 0, 0 };
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, const matrix4x4& aTransform)
{
	static_cast<void>(aClump);
	static_cast<void>(aTransform);
}

void scythe::D3D11GraphicsScene::UpdateClumpNumVertices(ClumpID aClump, uint16 aNumVertices)
{
	static_cast<void>(aClump);
	static_cast<void>(aNumVertices);
}

void scythe::D3D11GraphicsScene::UpdateClumpNumIndices(ClumpID aClump, uint32 aNumIndices)
{
	static_cast<void>(aClump);
	static_cast<void>(aNumIndices);
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, float32* apVertexData, ulargeint aCurrentAttemptedAllocationSize)
{
	static_cast<void>(aClump);
	static_cast<void>(apVertexData);
	static_cast<void>(aCurrentAttemptedAllocationSize);
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, uint16* apIndexData, ulargeint aCurrentAttemptedAllocationSize)
{
	static_cast<void>(aClump);
	static_cast<void>(apIndexData);
	static_cast<void>(aCurrentAttemptedAllocationSize);
}

void scythe::D3D11GraphicsScene::UpdateClump(ClumpID aClump, IMaterial* aiMaterial)
{
	static_cast<void>(aClump);
	static_cast<void>(aiMaterial);
}

void scythe::D3D11GraphicsScene::UpdateLight(LightID aLight, float3 aLightPos)
{
	static_cast<void>(aLight);
	static_cast<void>(aLightPos);
}

void scythe::D3D11GraphicsScene::DismissClump(ClumpID& aClump)
{
	static_cast<void>(aClump);
}

void scythe::D3D11GraphicsScene::DismissObject(ObjectID aObject)
{
	static_cast<void>(aObject);
}

void scythe::D3D11GraphicsScene::DismissLight(LightID aLight)
{
	static_cast<void>(aLight);
}

scythe::IGraphicsDevice* scythe::D3D11GraphicsScene::GetParent()
{
	return i_GraphicsDevice;
}

void scythe::D3D11GraphicsScene::Render(IGraphicsPipeline* aiPipeline, const matrix4x4& aPV, float3 aCameraPos)
{
	static_cast<void>(aiPipeline);
	static_cast<void>(aPV);
	static_cast<void>(aCameraPos);
}

void scythe::D3D11GraphicsScene::AlbedoRender(const matrix4x4& aPV)
{
	static_cast<void>(aPV);
}
#endif // SC_REFERENCE

void scythe::D3D11GraphicsScene::Dismiss()
{
	SC_SMART_CHECK(SC_TRY_LOCK(h_GeneralMutex), "Inappropriate access to a d3d11 graphics scene during dismissal");
#if SC_REFERENCE
	// Objects still alive at this point are owned by the scene and are released with it.
	for (D3D11Object* p_Object : m_Objects) {
		if (!p_Object) continue;
		SC_IFNOTNULLRELEASE(p_Object->i_IndexBuffer);
		SC_IFNOTNULLRELEASE(p_Object->i_VertexBuffer);
		delete p_Object;
	}
	m_Objects.clear();
#endif // SC_REFERENCE
	SC_IFNOTNULLRELEASE(i_AlbedoConstantBuffer);
	SC_IFNOTNULLRELEASE(i_AlbedoPixelShader);
	SC_IFNOTNULLRELEASE(i_AlbedoVertexShader);
	SC_IFNOTNULLRELEASE(i_InputLayout);
	SC_IFNOTNULLRELEASE(i_WhiteSampler);
	SC_IFNOTNULLRELEASE(i_WhiteTexture);
	SC_IFNOTNULLRELEASE(i_WhiteTextureSRV);
	SC_UNLOCK(h_GeneralMutex);
	delete this;
}

#endif // SC_ALLOW_D3D11
