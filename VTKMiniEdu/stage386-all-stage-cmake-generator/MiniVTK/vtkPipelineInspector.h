#pragma once

#include <sstream>
#include <string>
#include <vector>

class vtkPipelineInspector
{
public:
  vtkPipelineInspector()
  {
  }

  void AddNode(const char* name, int inputPorts, int outputPorts)
  {
    Node node;
    node.Name = name ? name : "";
    node.InputPorts = this->Clamp(inputPorts);
    node.OutputPorts = this->Clamp(outputPorts);
    this->Nodes.push_back(node);
  }

  void AddConnection(const char* producerName, int outputPort,
    const char* consumerName, int inputPort)
  {
    Connection connection;
    connection.ProducerName = producerName ? producerName : "";
    connection.OutputPort = this->Clamp(outputPort);
    connection.ConsumerName = consumerName ? consumerName : "";
    connection.InputPort = this->Clamp(inputPort);
    this->Connections.push_back(connection);
  }

  int GetNumberOfNodes() const { return static_cast<int>(this->Nodes.size()); }
  int GetNumberOfConnections() const { return static_cast<int>(this->Connections.size()); }

  const char* GetNodeName(int index) const
  {
    const Node* node = this->GetNode(index);
    return node ? node->Name.c_str() : "";
  }

  int GetInputPortCount(const char* nodeName) const
  {
    const Node* node = this->FindNode(nodeName);
    return node ? node->InputPorts : 0;
  }

  int GetOutputPortCount(const char* nodeName) const
  {
    const Node* node = this->FindNode(nodeName);
    return node ? node->OutputPorts : 0;
  }

  std::string BuildReport() const
  {
    std::ostringstream report;
    report << "Pipeline nodes:";
    for (std::size_t i = 0; i < this->Nodes.size(); ++i)
    {
      report << "\n" << this->Nodes[i].Name
             << " inputs=" << this->Nodes[i].InputPorts
             << " outputs=" << this->Nodes[i].OutputPorts;
    }

    report << "\nConnections:";
    for (std::size_t i = 0; i < this->Connections.size(); ++i)
    {
      report << "\n" << this->Connections[i].ProducerName
             << "[" << this->Connections[i].OutputPort << "] -> "
             << this->Connections[i].ConsumerName
             << "[" << this->Connections[i].InputPort << "]";
    }
    return report.str();
  }

private:
  struct Node
  {
    std::string Name;
    int InputPorts;
    int OutputPorts;
  };

  struct Connection
  {
    std::string ProducerName;
    int OutputPort;
    std::string ConsumerName;
    int InputPort;
  };

  int Clamp(int value) const
  {
    return value < 0 ? 0 : value;
  }

  const Node* GetNode(int index) const
  {
    if (index < 0 || index >= static_cast<int>(this->Nodes.size()))
    {
      return 0;
    }
    return &this->Nodes[static_cast<std::size_t>(index)];
  }

  const Node* FindNode(const char* nodeName) const
  {
    const std::string name = nodeName ? nodeName : "";
    for (std::size_t i = 0; i < this->Nodes.size(); ++i)
    {
      if (this->Nodes[i].Name == name)
      {
        return &this->Nodes[i];
      }
    }
    return 0;
  }

  std::vector<Node> Nodes;
  std::vector<Connection> Connections;
};
