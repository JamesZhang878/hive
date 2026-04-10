cmake_minimum_required(VERSION 3.16)

project(Hive)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_PREFIX_PATH "/usr/local/opt/grpc;/usr/local/opt/abseil;/usr/local/opt/protobuf")

include(cmake/common.cmake)

# Proto file
get_filename_component(hive_proto "proto/control_plane.proto" ABSOLUTE)
get_filename_component(hive_proto_path "${hive_proto}" DIRECTORY)

# Generated sources
set(hive_proto_srcs "${CMAKE_CURRENT_BINARY_DIR}/control_plane.pb.cc")
set(hive_proto_hdrs "${CMAKE_CURRENT_BINARY_DIR}/control_plane.pb.h")
set(hive_grpc_srcs "${CMAKE_CURRENT_BINARY_DIR}/control_plane.grpc.pb.cc")
set(hive_grpc_hdrs "${CMAKE_CURRENT_BINARY_DIR}/control_plane.grpc.pb.h")
add_custom_command(
      OUTPUT "${hive_proto_srcs}" "${hive_proto_hdrs}" "${hive_grpc_srcs}" "${hive_grpc_hdrs}"
      COMMAND ${_PROTOBUF_PROTOC}
      ARGS --grpc_out "${CMAKE_CURRENT_BINARY_DIR}"
        --cpp_out "${CMAKE_CURRENT_BINARY_DIR}"
        -I "${hive_proto_path}"
        --plugin=protoc-gen-grpc="${_GRPC_CPP_PLUGIN_EXECUTABLE}"
        "${hive_proto}"
      DEPENDS "${hive_proto}")
    
# hive_grpc_proto
add_library(hive_grpc_proto
  ${hive_grpc_srcs}
  ${hive_grpc_hdrs}
  ${hive_proto_srcs}
  ${hive_proto_hdrs})
target_link_libraries(hive_grpc_proto
  absl::check
  ${_REFLECTION}
  ${_GRPC_GRPCPP}
  ${_PROTOBUF_LIBPROTOBUF})

target_include_directories(hive_grpc_proto PUBLIC ${CMAKE_CURRENT_BINARY_DIR})

# Agent
add_executable(agent "src/agent/main.cc")
target_link_libraries(agent
  hive_grpc_proto
  absl::check
  absl::flags
  absl::flags_parse
  absl::log
  absl::log_initialize
  ${_REFLECTION}
  ${_GRPC_GRPCPP}
  ${_PROTOBUF_LIBPROTOBUF})

# Controller
add_executable(controller
  "src/controller/main.cc"
  "src/controller/controller_service.cc")
target_link_libraries(controller
  hive_grpc_proto
  absl::check
  absl::flags
  absl::flags_parse
  absl::log
  absl::log_initialize
  ${_REFLECTION}
  ${_GRPC_GRPCPP}
  ${_PROTOBUF_LIBPROTOBUF})