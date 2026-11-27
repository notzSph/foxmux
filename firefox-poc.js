/*
 * Manual privileged Firefox Browser Console experiment.
 * This is not a supported foxmux backend and has not been run here.
 * Open the Browser Console for one Firefox window and evaluate this file.
 */
(async function foxmuxSplitViewProbe() {
	const urls = [
		"https://example.com/?foxmux=1",
		"https://example.org/?foxmux=2",
		"https://example.net/?foxmux=3",
		"https://www.mozilla.org/?foxmux=4",
	];
	const tabs = urls.map(uri => gBrowser.addTab(uri, { inBackground: true }));
	let splitView = null;
	try {
		splitView = gBrowser.addTabSplitView(tabs);
		gBrowser.selectedTab = tabs[0];
		await new Promise(resolve => setTimeout(resolve, 1500));
		const visibleBrowserIds = gBrowser.splitViewBrowsers.map(browser => browser.id);
		const result = {
			requestedNativeTabs: tabs.length,
			createdSplitView: Boolean(splitView),
			activeSplitViewBrowsers: visibleBrowserIds.length,
			browserIds: visibleBrowserIds,
			allTabsRemainInWindow: tabs.every(tab => tab.ownerDocument.defaultView === window),
		};
		console.info("foxmux native Split View probe", result);
		return result;
	} catch (error) {
		console.error("foxmux native Split View probe failed", error);
		throw error;
	}
})();
