// Copyright (c) 2020 PaddlePaddle Authors. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once
// common args

extern constexpr auto FLAGS_use_gpu = false;       // Infering with GPU or CPU.
extern constexpr auto FLAGS_use_tensorrt = false;  // Whether use tensorrt.
extern constexpr auto FLAGS_gpu_id = 0;        // Device id of GPU to execute.
extern constexpr auto FLAGS_gpu_mem = 4000;    // GPU id when infering with GPU.
extern constexpr auto FLAGS_cpu_threads = 10;  // Num of threads with CPU.
extern constexpr auto FLAGS_enable_mkldnn =
    true;  // Whether use mkldnn with CPU.
extern constexpr auto FLAGS_precision =
    "fp32";  // Precision be one of fp32/fp16/int8
extern constexpr auto FLAGS_benchmark = false;     // Whether use benchmark.
extern constexpr auto FLAGS_output = "./output/";  // Save benchmark log path.
extern constexpr auto FLAGS_image_dir =
    "D:/AI_Project/ocr_deploy-master/Picture2.png";
extern constexpr auto FLAGS_type =
    "ocr";  // Perform ocr or structure, the value is selected in
            // ['ocr','structure'].

// detection related
extern constexpr auto FLAGS_det_model_dir =
    "D:/AI_Project/ocr_deploy-master/ocr_v3/det";
extern constexpr auto FLAGS_limit_type = "max";
extern constexpr auto FLAGS_limit_side_len = 960;
extern constexpr auto FLAGS_det_db_thresh = 0.3;
extern constexpr auto FLAGS_det_db_box_thresh = 0.6;
extern constexpr auto FLAGS_det_db_unclip_ratio = 1.5;
extern constexpr auto FLAGS_use_dilation = false;
extern constexpr auto FLAGS_det_db_score_mode = "slow";
extern constexpr auto FLAGS_visualize = true;

// classification related
extern constexpr auto FLAGS_use_angle_cls = true;
extern constexpr auto FLAGS_cls_model_dir =
    "D:/AI_Project/ocr_deploy-master/ocr_v3/cls";
extern constexpr auto FLAGS_cls_thresh = 0.9;
extern constexpr auto FLAGS_cls_batch_num = 1;
// recognition related

extern constexpr auto FLAGS_rec_model_dir =
    "D:/AI_Project/ocr_deploy-master/ocr_v3/rec";
                                                      // model.
extern constexpr auto FLAGS_rec_batch_num = 1;       // rec_batch_num
extern constexpr auto FLAGS_rec_char_dict_path =
    "D:/AI_Project/ocr_deploy-master/ocr_v3/en_dict.txt";
                                                                        // of
                                                                        // dictionary.
extern constexpr auto FLAGS_rec_img_h = 32;   // rec image height
extern constexpr auto FLAGS_rec_img_w = 320;  // rec image width

// forward related

extern constexpr auto FLAGS_det = true;  // Whether use det in forward.
extern constexpr auto FLAGS_rec = true;   // Whether use rec in forward.
extern constexpr auto FLAGS_cls = true;  // Whether use cls in forward.