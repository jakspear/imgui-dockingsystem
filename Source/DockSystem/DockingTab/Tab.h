#pragma once
#include "..//Source/includes.h"

template<typename T>

using Array = std::vector<T>;

namespace JSDK {





	class Tabs {

	public:

		static void TabsCreation(int TabCount, Array<const char*>& TabsName);
	};


	struct Tab {


		static void DockBegin();

	};





}