#include <iostream>
#include <memory>
#include <vector>
struct node
{
	int Key;
	std::unique_ptr<node> Next;

	node(int Key) : Key(Key), Next(nullptr) {};
};

class hashSet
{
public:
	hashSet(int size) : Size(size), Table(size) {};
	
	bool Remove(int Key)
	{
		int Idx = Hash(Key);
		node *Curr = Table[Idx].get();
		node *Prev = nullptr;

		while(Curr != nullptr)
		{
			if(Curr->Key == Key)
			{
				if(Prev == nullptr)
				{
					Table[Idx] = std::move(Curr->Next);
				}
				else
				{
					Prev->Next = std::move(Curr->Next);
				}
				return true;
			}
			Prev = Curr;
			Curr = Curr->Next.get();
		}
		return false;
	}

	bool Insert(int Key)
	{
		int Idx = Hash(Key);

		node* Curr = Table[Idx].get();
		//Uncomment if you want avoid saving the same element
		/*while (Curr != NULL)
		{
			if(Curr->Key == Key)
				return false;
			Curr = Curr->Next.get();
		}*/

		auto NewNode = std::make_unique<node>(Key);
		NewNode->Next = std::move(Table[Idx]);
		Table[Idx] = std::move(NewNode);
		return true;
	}

	void Print() const
	{
		for(int i = 0; i < Size; ++i)
		{
			node* Curr = Table[i].get();
			while (Curr != NULL)
			{
				std::cout << Curr->Key<<" ";
				Curr = Curr->Next.get();
			}
			if(Curr != NULL)
				std::cout << std::endl;
		}
	}
private:
	unsigned int Hash(int Key)
	{
		if (Key < 0)
		{
			Key = -Key;
		}
		int Idx = (Key*145) % Size;
		return Idx;
	}

	int Size;
	std::vector<std::unique_ptr<node>>Table;
};
