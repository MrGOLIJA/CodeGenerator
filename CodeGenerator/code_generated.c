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
	OutputBlock command;
}model;