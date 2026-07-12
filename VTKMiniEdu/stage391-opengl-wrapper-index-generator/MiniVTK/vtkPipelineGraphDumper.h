#ifndef MINI_VTK_PIPELINE_GRAPH_DUMPER_H
#define MINI_VTK_PIPELINE_GRAPH_DUMPER_H

#include "vtkAlgorithmOutput.h"
#include "vtkPolyDataAlgorithm.h"

#include <map>
#include <sstream>
#include <string>
#include <vector>

class vtkPipelineGraphDumper
{
public:
  static std::string Dump(vtkPolyDataAlgorithm* root)
  {
    vtkPipelineGraphDumper dumper;
    dumper.Visit(root);
    return dumper.BuildText();
  }

private:
  struct Edge
  {
    int FromNode;
    int FromPort;
    int ToNode;
    int ToPort;
  };

  int Visit(vtkPolyDataAlgorithm* algorithm)
  {
    if (!algorithm)
    {
      return -1;
    }

    std::map<vtkPolyDataAlgorithm*, int>::iterator found = this->NodeIds.find(algorithm);
    if (found != this->NodeIds.end())
    {
      return found->second;
    }

    const int nodeId = static_cast<int>(this->Nodes.size());
    this->NodeIds[algorithm] = nodeId;
    this->Nodes.push_back(algorithm);

    const int inputPorts = algorithm->GetNumberOfInputPorts();
    for (int port = 0; port < inputPorts; ++port)
    {
      const int connections = algorithm->GetNumberOfInputConnections(port);
      for (int index = 0; index < connections; ++index)
      {
        vtkAlgorithmOutput* connection = algorithm->GetInputConnection(port, index);
        vtkPolyDataAlgorithm* producer = connection ? connection->GetProducer() : 0;
        const int producerNode = this->Visit(producer);
        if (producerNode >= 0)
        {
          Edge edge = {
            producerNode,
            connection ? connection->GetIndex() : 0,
            nodeId,
            port
          };
          this->Edges.push_back(edge);
        }
      }
    }

    return nodeId;
  }

  std::string BuildText() const
  {
    std::ostringstream stream;
    stream << "nodes=" << this->Nodes.size() << "\n";
    for (size_t i = 0; i < this->Nodes.size(); ++i)
    {
      vtkPolyDataAlgorithm* node = this->Nodes[i];
      stream << "node" << i
             << " name=" << (node ? node->GetDebugName() : std::string())
             << " outputs=" << (node ? node->GetNumberOfOutputPorts() : 0)
             << " inputs=" << (node ? node->GetNumberOfInputPorts() : 0)
             << "\n";
    }
    for (size_t i = 0; i < this->Edges.size(); ++i)
    {
      const Edge& edge = this->Edges[i];
      stream << "edge node" << edge.FromNode << ":" << edge.FromPort
             << " -> node" << edge.ToNode << ":" << edge.ToPort << "\n";
    }
    return stream.str();
  }

  std::map<vtkPolyDataAlgorithm*, int> NodeIds;
  std::vector<vtkPolyDataAlgorithm*> Nodes;
  std::vector<Edge> Edges;
};

#endif
