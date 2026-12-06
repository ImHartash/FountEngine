#pragma once
#include <vector>
#include <unordered_map>
#include <memory>
#include <type_traits>
#include "systems/CSystemManager.hpp"
#include "systems/logsystem/CLogSystem.hpp"
#include "game/effects/IPostEffect.hpp"
#include "game/effects/tonemapping/CToneMappingEffect.hpp"
#include "CDXRenderTarget/CDXRenderTarget.hpp"

class CPostProcessSystem {
public:
	bool Initialize(int nWidth, int nHeight, ID3D11Device* pDevice);

	CDXRenderTarget* Process(CDXRenderTarget* pOffscreenTexture, ID3D11DeviceContext* pDeviceContext);
	void OnResize(int nWidth, int nHeight, ID3D11Device* pDevice);

	template<typename T>
	bool InitializeHDREffect(const std::wstring& wstrShaderFile, const std::string& strEffectName, ID3D11Device* pDevice);
	template<typename T>
	bool InitializeLDREffect(const std::wstring& wstrShaderFile, const std::string& strEffectName, ID3D11Device* pDevice);

	// Getter
	IPostEffect* GetEffectByName(const std::string& strEffectName) const;

private:
	CDXRenderTarget m_HDRTexture1;
	CDXRenderTarget m_HDRTexture2;

	CDXRenderTarget m_LDRTexture1;
	CDXRenderTarget m_LDRTexture2;

	std::vector<std::unique_ptr<IPostEffect>> m_vecHDREffects;
	std::vector<std::unique_ptr<IPostEffect>> m_vecLDREffects;
	std::unordered_map<std::string, IPostEffect*> m_mapEffectsRegistry;

	CToneMappingEffect m_ToneMappingEffect;

	uint32_t m_nWidth;
	uint32_t m_nHeight;
};

template<typename T>
inline bool CPostProcessSystem::InitializeHDREffect(const std::wstring& wstrShaderFile, 
	const std::string& strShaderName, ID3D11Device* pDevice) {
	static_assert(std::is_base_of<IPostEffect, T>::value, "Template must derive from IPostEffect");

	if (m_mapEffectsRegistry.find(strShaderName) != m_mapEffectsRegistry.end()) {
		LOG_WARNING("Failed to initialize HDR post-effect. Name %s is already in use.", strShaderName.c_str());
		return false;
	}

	std::unique_ptr<T> pEffect = std::make_unique<T>();
	if (!pEffect->InitializeEffect(wstrShaderFile, pDevice, m_nWidth, m_nHeight))
		return false;

	m_mapEffectsRegistry[strShaderName] = pEffect.get();
	m_vecHDREffects.push_back(std::move(pEffect));
	return true;
}

template<typename T>
inline bool CPostProcessSystem::InitializeLDREffect(const std::wstring& wstrShaderFile, 
	const std::string& strShaderName, ID3D11Device* pDevice) {
	static_assert(std::is_base_of<IPostEffect, T>::value, "Template must derive from IPostEffect");

	if (m_mapEffectsRegistry.find(strShaderName) != m_mapEffectsRegistry.end()) {
		LOG_WARNING("Failed to initialize LDR post-effect. Name %s is already in use.", strShaderName.c_str());
		return false;
	}

	std::unique_ptr<T> pEffect = std::make_unique<T>();
	if (!pEffect->InitializeEffect(wstrShaderFile, pDevice, m_nWidth, m_nHeight))
		return false;

	m_mapEffectsRegistry[strShaderName] = pEffect.get();
	m_vecLDREffects.push_back(std::move(pEffect));
	return true;
}