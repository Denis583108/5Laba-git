#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <windows.h>

class Detail {
    private:
        int id;
		std::string name;
protected:
	std::string description;
	Detail(int id, std::string name, std::string description) : id(id), name(name), description(description) {}

public:
	virtual void print() const {
		std::cout << "ID: " << id << ", Имя: " << name << ", Описание: " << description << std::endl;
	}

	template <typename T>
	friend void addDetail(
		std::vector<std::unique_ptr<Detail>>& details,
		std::unique_ptr<T> object);

	static std::unique_ptr<Detail> create(
		int id, std::string name, std::string description)
	{
		struct ConcreteDetail : Detail {
			ConcreteDetail(int i, std::string n, std::string d)
				: Detail(i, n, d) {
			}
		};

		return std::make_unique<ConcreteDetail>(
			id, name, description);
	}

	int getDetailId() const{
		return id;
	}

	std::string getDetailName() const{
		return name;
	}

};

class Assembly: public Detail {
	private:
		std::string assemblyName;
		int assemblyId;
		std::vector<int> detailsID;
	protected:
		Assembly(int id, std::string name, std::string description, int assemblyId, std::string assemblyName, std::vector<int> detailsID)
			: Detail(id, name, description), assemblyId(assemblyId), assemblyName(assemblyName), detailsID(std::move(detailsID)) {}

	public:
		void print() const override {
			std::cout << "\n=== Сборка ===\n";
			std::cout << "Имя сборки: " << assemblyName << '\n';

			Detail::print();
		}

		static std::unique_ptr<Assembly> create(
			int id, std::string name, std::string description,
			int assemblyId, std::string assemblyName, std::vector<int> detailsID)
		{
			struct ConcreteAssembly : Assembly {
				ConcreteAssembly(int i, std::string n, std::string d,
					int ai, std::string an, std::vector<int> ids)
					: Assembly(i, n, d, ai, an, std::move(ids)) {
				}
			};

			return std::make_unique<ConcreteAssembly>(
				id, name, description, assemblyId, assemblyName, std::move(detailsID));
		}

		void printDetails(const std::vector<std::unique_ptr<Detail>>& details) const {
			std::cout << "Детали сборки:\n";
			for (const auto& detailId : detailsID) {
				for (const auto& detail : details) {
					if (detail->getDetailId() == detailId) {
						std::cout << "  - ID: " << detail->getDetailId()
							<< ", Имя: " << detail->getDetailName() << '\n';
						break;
					}
				}
			}
		}

		
};

template <typename T>
void addDetail(std::vector<std::unique_ptr<Detail>>& details,
	std::unique_ptr<T> object)
{
	details.push_back(std::move(object));
}

int main()
{
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	setlocale(LC_ALL, ".UTF8");

	std::vector<std::unique_ptr<Detail>> details;

	details.push_back(
		Detail::create(1, "Болт", "Крепёжная деталь")
	);

	details.push_back(
		Detail::create(2, "Шестерня", "Зубчатое колесо")
	);

	details.push_back(
		Detail::create(3, "Вал", "Передача вращения")
	);

	addDetail(details, Assembly::create(
		101,
		"Редуктор",
		"Механизм передачи вращения",
		101,
		"Механическая сборка",
		{ 1, 2, 3 }
	));

	addDetail(details, Assembly::create(
		102,
		"Привод",
		"Механизм привода",
		102,
		"Приводная сборка",
		{ 1, 3 }
	));


	for (const auto& item : details) {
		item->print();

		if (auto assembly = dynamic_cast<const Assembly*>(item.get())) {
			assembly->printDetails(details);
		}

		std::cout << "------------------\n";
	}

	return 0;
}

