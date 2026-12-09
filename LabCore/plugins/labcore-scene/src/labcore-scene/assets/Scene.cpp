#include "Scene.h"
#include "scenecomponents/NameTag.h"

namespace PH::LabCore {

	LC_SCENE_API entt::entity getEntityByTag(Scene* scene, const char* tag) {
		auto v = scene->registry.view<Tag>();

		for (entt::entity ent : v) {
			auto& t = scene->registry.get<Tag>(ent);

			if (Base::stringCompare(tag, t.name.getC_Str())) {
				return ent;
			}
		}

		return entt::null;
	}

	LC_SCENE_API entt::entity getEntityByID(Scene* scene, Engine::UUID tag) {
		auto v = scene->registry.view<Tag>();
		
		for (entt::entity ent : v) {
			auto& t = scene->registry.get<Tag>(ent);

			if (t.id == tag) {
				return ent;
			}
		}

		return entt::null;
	}

	entt::entity createEntity(Scene* scene, const char* tag) {
		auto e = createEntity(scene);
		addComponent<Tag>(scene, e, { Engine::String::create(tag), Engine::createRandomUUID() });
		return e;
	}

	Engine::UUID getEntityUUID(Scene* scene, entt::entity ent) {
		if (hasComponent<Tag>(scene, ent)) {
			return getComponent<Tag>(scene, ent).id;
		}

		return 0;
	}

	LC_SCENE_API Engine::ArrayList<SceneComponentDescription> Scene::scenecomponentdescriptions = {};

	Scene::Properties defaultprops{};
	Scene::Properties* currentsceneproperties = &defaultprops;

	Scene::Properties* getCurrentSceneProperties() {
		return currentsceneproperties;
	}

	void setCurrentSceneProperties(Scene::Properties* props) {
		currentsceneproperties = props;
	}

	void Scene::addComponentDescription(const SceneComponentDescription& desc) {
		Scene::scenecomponentdescriptions.pushBack(desc);
	}

	void serializeScene(YAML::Emitter& out, Scene* scene) {
		out << YAML::BeginMap;
		out << YAML::Key << "entities" << YAML::Value << YAML::BeginSeq;
		for (entt::entity ent : scene->registry.view<entt::entity>()) {

			//entity map
			out << YAML::BeginMap;
			out << YAML::Key << "components" << YAML::Value << YAML::BeginMap;
			for (const SceneComponentDescription& desc : Scene::scenecomponentdescriptions) {

				PH_DEBUG_ASSERT(desc.hasComponent_, "component description doesnt have a hascomponentFN");
				if (desc.hasComponent_(ent, scene)) {
					PH_DEBUG_ASSERT(desc.serializeComponent_, "component description doesnt have a serializeFN");

					//description name is primary key to find the component
					out << YAML::Key << desc.name.getC_Str() << YAML::Value;
					desc.serializeComponent_(out, ent, scene);
				}
			}

			//end component map
			out << YAML::EndMap;

			//end entity map
			out << YAML::EndMap;
		}

		//end entity list
		out << YAML::EndSeq;

		//end scenemap
		out << YAML::EndMap;
	}

	void deserializeScene(YAML::Node node, Scene* scene) {
		initScene(scene);

		if (!node["entities"]) {
			return;
		}

		for (YAML::Node entitynode : node["entities"]) {
			entt::entity entity = createEntity(scene);

			if (!entitynode["components"]) {
				continue;
			}

			YAML::Node componentsnode = entitynode["components"];

			for (const SceneComponentDescription& desc : Scene::scenecomponentdescriptions) {
				if (componentsnode[desc.name.getC_Str()]) {
					PH_DEBUG_ASSERT(desc.deserializeComponent_, "component description doesnt have a deserializeFN");
					desc.deserializeComponent_(componentsnode[desc.name.getC_Str()], entity, scene);
				}
			}
		}
	}

	void destroyScene(Scene* scene) {
		scene->registry.~basic_registry();
	}

	Scene createScene() {
		Scene scene;
		scene.registry = entt::registry();
		scene.selected = entt::null;
		return scene;
	}

	void initScene(Scene* scene) {
		new (&scene->registry) entt::registry{};
		scene->selected = entt::null;
	}

	Engine::AssetDescription createSceneAssetDescription() {

		Engine::AssetDescription d{};
		d.localdatasize = sizeof(Scene);
		d.deserialize_ = (Engine::deserializeAsset)deserializeScene;
		d.serialize_ = (Engine::SerializeAsset)serializeScene;
		d.destroy_ = (Engine::destroyAsset)destroyScene;
		d.extension = ".lcscene";
		d.id = Scene::getAssetDescriptionID();
		return d;
	}


}