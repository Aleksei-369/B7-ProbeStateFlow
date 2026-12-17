function Confirmed = UpdateChartUI(chartMode)
    persistent fig confirmed modalShown singleShown lastMode
    
    if isempty(confirmed)
        confirmed = uint8(0);
        modalShown = false;
        singleShown = false;
        lastMode = CM.None;
    end
    
    % Быстрый выход, если состояние не менялось и нет активных действий
    if (chartMode == lastMode) && (confirmed == 0) && ~isempty(fig) && isvalid(fig)
        Confirmed = uint8(0);
        return;
    end
    lastMode = chartMode;

    singleData = {
        'S2C', 'Совм. (Single)', '2.25 МГц';
        'S5C', 'Совм. (Single)', '5 МГц'
    };
    dualData = {
        'A5',  'Р/С (Dual)', '5 МГц';
        'A10', 'Р/С (Dual)', '10 МГц'
    };

    switch chartMode
        % --- 1. МОДАЛЬНОЕ ОКНО: ПОДТВЕРЖДЕНИЕ / ВЫБОР Р/С ПЭП ---
        case CM.WaitDualProbeSelect
            if ~modalShown
                modalShown = true;
                closeActiveFig();
                
                msg = sprintf('Автоматически определен датчик: A5.\nПодтвердить выбор?');
                answer = questdlg(msg, 'Автоопределение ПЭП', 'Да', 'Нет', 'Да');
                
                if strcmp(answer, 'Нет')
                    mFig = createProbeTable('Выбор Р/С ПЭП', dualData, true);
                    uiwait(mFig);
                    if isvalid(mFig), close(mFig); drawnow; end
                end
                confirmed = uint8(1);
            end

        % --- 2. МОДАЛЬНОЕ ОКНО: СБРОС ЗАБЛОКИРОВАННОГО НУЛЯ ---
        case CM.WaitZeroPE_Confirm
            if ~modalShown
                modalShown = true;
                closeActiveFig();
                
                fig = uifigure('Name', 'Предупреждение Метрологии', 'Position', [550 550 320 160], 'WindowStyle', 'modal');
                fig.Color = [0.95 0.95 0.95];
                
                gl = uigridlayout(fig, [2, 1]);
                gl.RowHeight = {'1x', 40}; gl.Padding = [20 20 20 20]; gl.RowSpacing = 15;
                
                lbl = uilabel(gl, 'Text', sprintf('Поднимите ПЭП и протрите рабочую поверхность.'), ...
                    'HorizontalAlignment', 'center', 'FontWeight', 'bold', 'FontSize', 11, 'WordWrap', 'on');
                lbl.Layout.Row = 1; lbl.Layout.Column = 1;
                
                btnOk = uibutton(gl, 'Text', 'Датчик очищен (ОК)', 'FontWeight', 'bold', ...
                    'BackgroundColor', [0.8 0.9 0.8], 'ButtonPushedFcn', @(~, ~) uiresume(fig));
                btnOk.Layout.Row = 2; btnOk.Layout.Column = 1;
                
                drawnow;
                uiwait(fig);
                
                if isvalid(fig)
                    confirmed = uint8(1);
                    close(fig);
                    drawnow;
                end
            end

        % --- 3. НЕБЛОКИРУЮЩЕЕ ОКНО: ВЫБОР СОВМЕЩЕННОГО ПЭП ---
        case CM.WaitSingleProbeSelect
            % ИСПРАВЛЕНО: Открываем окно только 1 раз за вход в это состояние
            if ~singleShown
                singleShown = true;
                confirmed = uint8(0);
                fig = createProbeTable('Выбор совмещенного ПЭП', singleData, false);
                drawnow;
            end
            
            % Если пользователь закрыл окно крестиком, тоже считаем за подтверждение
            if ~isempty(fig) && ~isvalid(fig) && (confirmed == 0)
                confirmed = uint8(1);
            end

        % --- ВСЕ ОСТАЛЬНЫЕ СОСТОЯНИЯ: ЧИСТИМ ЭКРАН И СБРАСЫВАЕМ ФЛАГИ ---
        otherwise
            closeActiveFig();
            confirmed = uint8(0);
            modalShown = false;
            singleShown = false; % Сбрасываем замок только при реальном выходе из состояния!
    end
    
    Confirmed = uint8(confirmed);

    function closeActiveFig()
        if ~isempty(fig) && isvalid(fig)
            close(fig);
            drawnow;
        end
    end

    function tFig = createProbeTable(winTitle, probeList, isModal)
        winStyle = 'normal';
        if isModal, winStyle = 'modal'; end
        
        tFig = uifigure('Name', winTitle, 'Position', [520 520 280 185], 'WindowStyle', winStyle);
        
        gl = uigridlayout(tFig, [2, 1]);
        gl.RowHeight = {'1x', 35};
        gl.Padding = [15 15 15 15];
        gl.RowSpacing = 10;
        
        tbl = uitable(gl, 'Data', probeList, ...
            'ColumnName', {'Датчик', 'Тип', 'Частота'}, ...
            'RowName', {}, ...
            'ColumnWidth', {'1x', '2x', '1x'}, ...
            'SelectionType', 'row', ...
            'Multiselect', 'off');
        tbl.Selection = 1;
        tbl.Layout.Row = 1; tbl.Layout.Column = 1;
        
        btnOk = uibutton(gl, 'Text', 'Подтвердить (ОК)', 'FontWeight', 'bold', ...
            'ButtonPushedFcn', @(~, ~) onTableConfirm(tFig, isModal));
        btnOk.Layout.Row = 2; btnOk.Layout.Column = 1;
    end

    function onTableConfirm(targetFig, isModal)
        if isModal
            uiresume(targetFig);
        else
            confirmed = uint8(1);
            if isvalid(targetFig), close(targetFig); drawnow; end
        end
    end
end