#include "VanillaFresnel.h"

#include "../I18n/I18n.h"
#include "Globals.h"
#include "ShaderCache.h"
#include "State.h"
#include "Utils/UI.h"

#define I18N_KEY_PREFIX "feature.vanilla_fresnel."

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(
	VanillaFresnel::Settings,
	Enable,
	EnableGGX,
	EnableGGXOnGrass,
	EnableDynamicCubemapsConversion,
	EnableEyeSpecialHandling,
	RoughnessMultiplier,
	SpecularRoughnessBlend,
	BaseF0Multiplier,
	MinF0,
	CubemapToF0Multiplier,
	ComplexMaterialF0Multiplier)

namespace
{
	constexpr auto IsEyeDescriptor = static_cast<std::uint32_t>(State::ExtraShaderDescriptors::IsEye);

	bool CheckboxFlag(const char* a_label, uint& a_value)
	{
		bool enabled = a_value != 0;
		if (!ImGui::Checkbox(a_label, &enabled))
			return false;
		a_value = enabled;
		return true;
	}

	bool NameContains(std::string_view a_name, std::string_view a_lowercase)
	{
		return !std::ranges::search(a_name, a_lowercase, [](char a, char b) { return std::tolower(static_cast<unsigned char>(a)) == b; }).empty();
	}

	bool IsEyeTechnique(const RE::BSLightingShader* a_shader)
	{
		return a_shader &&
		       SIE::ShaderCache::GetLightingTechnique(a_shader->currentRawTechnique) == SIE::ShaderCache::LightingShaderTechniques::Eye;
	}

	bool IsEyePass(const RE::BSLightingShader* a_shader, const RE::BSRenderPass* a_pass)
	{
		if (IsEyeTechnique(a_shader)) {
			return true;
		}

		if (!a_pass || !a_pass->shaderProperty) {
			return false;
		}

		// Lashes and brows are told apart by shape name only.
		if (a_pass->geometry && (NameContains(a_pass->geometry->name.c_str(), "lash") || NameContains(a_pass->geometry->name.c_str(), "brows"))) {
			return true;
		}

		const auto* lightingProperty = a_pass->shaderProperty->GetRTTI() == globals::rtti::BSLightingShaderPropertyRTTI.get() ?
		                                   static_cast<const RE::BSLightingShaderProperty*>(a_pass->shaderProperty) :
		                                   nullptr;
		if (!lightingProperty || !lightingProperty->material) {
			return false;
		}

		const auto feature = lightingProperty->material->GetFeature();
		if (feature == RE::BSShaderMaterial::Feature::kEye) {
			return true;
		}

		return feature == RE::BSShaderMaterial::Feature::kEnvironmentMap &&
		       a_pass->geometry &&
		       NameContains(a_pass->geometry->name.c_str(), "eye");
	}

	void UpdateEyePermutation(const RE::BSLightingShader* a_shader, const RE::BSRenderPass* a_pass)
	{
		auto& descriptor = globals::state->permutationData.ExtraShaderDescriptor;
		descriptor &= ~IsEyeDescriptor;

		if (IsEyePass(a_shader, a_pass)) {
			descriptor |= IsEyeDescriptor;
		}
	}

	struct BSLightingShader_SetupGeometry
	{
		static void thunk(RE::BSLightingShader* a_shader, RE::BSRenderPass* a_pass, uint32_t a_renderFlags)
		{
			UpdateEyePermutation(a_shader, a_pass);
			func(a_shader, a_pass, a_renderFlags);
		}
		static inline REL::Relocation<decltype(thunk)> func;
	};

}

void VanillaFresnel::PostPostLoad()
{
	stl::write_vfunc<0x6, BSLightingShader_SetupGeometry>(RE::VTABLE_BSLightingShader[0]);
	logger::info("[VanillaFresnel] Installed hooks - BSLightingShader_SetupGeometry");
}

void VanillaFresnel::RestoreDefaultSettings()
{
	settings = {};
}

void VanillaFresnel::LoadSettings(json& o_json)
{
	settings = o_json;
}

void VanillaFresnel::SaveSettings(json& o_json)
{
	o_json = settings;
}

void VanillaFresnel::DrawSettings()
{
	CheckboxFlag(T(TKEY("enable"), "Enable Vanilla Fresnel"), settings.Enable);
	CheckboxFlag(T(TKEY("enable_ggx"), "Enable Phong to GGX"), settings.EnableGGX);
	if (!settings.EnableGGX) {
		settings.EnableDynamicCubemapsConversion = false;
	}
	ImGui::BeginDisabled(!settings.EnableGGX);
	CheckboxFlag(T(TKEY("enable_dynamic_cubemaps_conversion"), "Enable Auto Cubemaps Conversion"), settings.EnableDynamicCubemapsConversion);
	ImGui::EndDisabled();

	ImGui::SliderFloat(T(TKEY("roughness_multiplier"), "Roughness Multiplier"), &settings.RoughnessMultiplier, 0.0f, 10.0f, "%.2f");
	ImGui::SliderFloat(T(TKEY("specular_roughness_blend"), "Specular Roughness Blend"), &settings.SpecularRoughnessBlend, 0.0f, 1.0f, "%.2f");
	ImGui::SliderFloat(T(TKEY("base_f0_multiplier"), "Base F0 Multiplier"), &settings.BaseF0Multiplier, 0.0f, 10.0f, "%.2f");
	ImGui::SliderFloat(T(TKEY("min_f0"), "Min F0"), &settings.MinF0, 0.0f, 0.04f, "%.3f");
	ImGui::SliderFloat(T(TKEY("cubemap_to_f0_multiplier"), "Cubemap to F0 Multiplier"), &settings.CubemapToF0Multiplier, 0.0f, 10.0f, "%.2f");
	ImGui::SliderFloat(T(TKEY("complex_material_f0_multiplier"), "Complex Material Env F0 Multiplier"), &settings.ComplexMaterialF0Multiplier, 0.0f, 10.0f, "%.2f");
}
