classdef CM < Simulink.IntEnumType
    % MATLAB enumeration class definition generated from template
    %   to track the active leaf state of ProbeStateFlow/Chart/SL_ProbeStateFlow/MainLogic.
    
    enumeration
        None(0),
		CalcDC(1),
		CheckConnectionRed(2),
		EE(3),
		PE_Meas(4),
		PE_Zero(5),
		WaitZeroPE_Confirm(6),
		DelayLine(7),
		CouplingSNR(8),
		WaitDualProbeSelect(9),
		PE_ZeroGainAdjust(10),
		PE_RedZeroCalc(11),
		PE_BlueZeroCalc(12),
		CheckBlue(13),
		WaitSingleProbeSelect(14),
		RedDisconnect(15)
    end

    methods (Static)

        function defaultValue = getDefaultValue()
            % GETDEFAULTVALUE  Returns the default enumerated value.
            %   If this method is not defined, the first enumeration is used.
            defaultValue = CM.None;
        end

        function dScope = getDataScope()
            % GETDATASCOPE  Specifies whether the data type definition should be imported from,
            %               or exported to, a header file during code generation.
            dScope = 'Auto';
        end

        function desc = getDescription()
            % GETDESCRIPTION  Returns a description of the enumeration.
            desc = 'enumeration to track active leaf state of ProbeStateFlow/Chart/SL_ProbeStateFlow/MainLogic';
        end

        function fileName = getHeaderFile()
            % GETHEADERFILE  Returns path to header file if non-empty.
            fileName = '';
        end

        function flag = addClassNameToEnumNames()
            % ADDCLASSNAMETOENUMNAMES  Indicate whether code generator applies the class name as a prefix
            %                          to the enumeration.
            flag = true;
        end

    end

end
