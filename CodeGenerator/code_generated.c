
struct{
	InportBlock setpoint;
	InportBlock feedback;
	SumBlock Add1;
	SumBlock Add2;
	SumBlock Add3;
	GainBlock I_gain;
	GainBlock P_gain;
	GainBlock Ts;
	DelayBlock Unit_Delay1;
}model;

void generated_step(){
	model.Add1 = model.setpoint + model.feedback;
	model.I_gain = model.Add1 * 2;
	model.P_gain = model.Add1 * 3;
	model.Unit_Delay1 = model.Add2;
	model.Add3 = model.Add2 + model.P_gain;
	model.Ts = model.I_gain * 0.01;
	model.Add2 = model.Unit_Delay1 + model.Ts;
}

static const ExitPorts ext_ports[] = 
{
	{ "setpoint", &model.setpoint, 1 },
	{ "feedback", &model.feedback, 1 },
	{ "command", &model.Add3, 1 },
};

const size_t ext_ports_size = sizeof(ext_ports);
