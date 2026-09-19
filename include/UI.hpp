#ifndef ___UI_HPP___
#define ___UI_HPP___


namespace UI
{
    void Init();
    void Clear();
    void End();


    struct Node
    {
        std::string name;
        std::vector<Node> children;
    };


    void ShowHierarchyNode(const Node& node, int& selectedId, int currentId);
}
#endif
