Embedding embedding;
Block block;
Rms_norm final_norm;
Linear head;
Cross_entropy entropy;
Adamw optimizer;
Tensor shifted;
float loss{0.0f};
