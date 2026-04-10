#include "controller_service.h"
#include <grpcpp/grpcpp.h>
#include <unordered_map>

unordered_map<int, ResourceNode> registered_nodes;

Status LifecycleService::RegisterNode(ServerContext *ctx, const RegRequest *req,
                                      RegResult *resp) {
  // Previously registered node
  int req_node_id = req->node_to_register().id();
  if (registered_nodes.find(req_node_id) != registered_nodes.end()) {
    std::cout << "Node id " << req_node_id << " already registered."
              << std::endl;
    return Status::CANCELLED;
  }

  // Register new node
  set<int> adj_nodes;
  int num_adj = req->node_to_register().adjacent_node_ids().size();

  for (int i = 0; i < num_adj; i++) {
    adj_nodes.insert(req->node_to_register().adjacent_node_ids().Get(i));
  }

  ResourceNode new_node{req_node_id, req->node_to_register().cpu(),
                            req->node_to_register().gpu(),
                            req->node_to_register().memory(), adj_nodes};

  registered_nodes.insert({req_node_id, new_node});

  std::cout << "Registered node [" << req_node_id << "]" << std::endl;
  
  resp->set_node_registered(true);
  return Status::OK;
};